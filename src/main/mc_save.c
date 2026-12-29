/*
 * Saving the game: the directory, its icon.sys, the icon read from the disc
 * and the save itself, a step a frame.
 */
#include "mc.h"

/* icon.sys's colour blocks, copied whole */
typedef struct {
    s32 v[4][4];
} Colors;

typedef struct {
    f32 v[3][4];
} Lights;

typedef struct {
    f32 v[4];
} Ambient;

/* bytes of the icon file written with every save */
#define MC_ICON_FILE_SIZE 0xDF5A

extern Colors mcIconSysBackground;
extern Lights mcIconSysLightDirection;
extern Lights mcIconSysLightColor;
extern Ambient mcIconSysAmbient;
extern char mcIconFileName[];
extern sceMcIconSys mcIconSys;
extern sceMcTblGetDir mcSaveDirEntry;
extern s32 mcResult;
extern s32 mcSaveError;
extern s32 mcSavePrevState;
extern void *mcSaveIconData;
extern s32 mcSaveIconSize;

extern char *strcpy(char *destination, const char *source);
extern void *memcpy(void *destination, const void *source, u32 size);
extern void *memset(void *memory, s32 value, u32 size);
extern s32 sprintf(char *buffer, const char *format, ...);

s32 mcSaveMakeDir(void);
s32 mcSaveCheckFile(const char *name, s32 size);
s32 mcSaveWriteFile(const char *name, const void *data, s32 size);
s32 mcSaveLoadIcon(const char *name, void **buffer, s32 *size);
s32 mcSaveGetCardInfo(s32 port);

void func_00253520(void) {
}

void func_00253528(void) {
}

void func_00253530(void) {
}

void func_00253538(void) {
}

/* Start saving: fill in the work area and the icon description. */
s32 mcSaveStart(s32 port, const char *name, void *data, s32 sectors, CardDate *stamp, s32 unk) {
    s32 slot;

    mcSyncWait();
    if (mcScreenState != MC_SAVE_IDLE) {
        return -1;
    }
    mcScreenState = MC_SAVE_MAKE_DIR;
    mcScreenStep = 0;
    mcWork.port = mcPortOfDrive(port);
    mcWork.data = data;
    mcWork.size = sectors << 9;
    mcWork.stamp = *stamp;
    mcWork.unk54 = unk;
    mcWork.result = 0;
    strcpy(mcWork.name, name);
    mcWork.path[0] = '/';
    strcpy(mcWork.path + 1, name);
    mcSaveProgress = 0;
    {
        char first[4] = STR_003FABA0;
        char second[4] = STR_003FABA0;

        slot = name[14] + (name[13] - '0') * 10 - 0x2F;
        memset(&mcIconSys, 0, sizeof(mcIconSys));
        strcpy(mcIconSys.head, STR_003FABA8);
        first[1] += slot % 10;
        second[1] += slot / 10;
        sprintf(mcIconSys.titleName, STR_003FABB0, second, first);
    }
    mcIconSys.offsLF = 0x20;
    mcIconSys.transRate = 0x60;
    *(Colors *)mcIconSys.bgColor = mcIconSysBackground;
    *(Lights *)mcIconSys.lightDir = mcIconSysLightDirection;
    *(Lights *)mcIconSys.lightColor = mcIconSysLightColor;
    *(Ambient *)mcIconSys.ambient = mcIconSysAmbient;
    strcpy(mcIconSys.fnameView, mcIconFileName);
    strcpy(mcIconSys.fnameCopy, mcIconFileName);
    strcpy(mcIconSys.fnameDel, mcIconFileName);
    return 0;
}

/* Make the save directory, a step per call. */
s32 mcSaveMakeDir(void) {
    s32 state[2];
    s32 r;
    McSaveWork *work = &mcWork;
    s32 port = mcWork.port;

    switch (mcScreenStep) {
    case 0:
        r = sceMcChdir(port, 0, work->path, 0);
        if (r < 0) {
            return MC_ERR_FAILED;
        }
        if (r != 0) {
            return -1;
        }
        mcScreenStep++;
    case 1:
        if (sceMcSync(1, &state[0], &state[1]) == sceMcExecRun) {
            break;
        }
        if (state[1] == sceMcResNoFormat) {
            return mcWork.result = MC_ERR_UNFORMATTED;
        }
        if (state[1] < -0xA) {
            return mcWork.result = MC_ERR_NO_CARD;
        }
        if (state[1] == sceMcResNoEntry) {
            r = sceMcMkdir(port, 0, mcWork.path);
            if (r < 0) {
                mcWork.result = MC_ERR_FAILED;
                return MC_ERR_FAILED;
            }
            if (r != 0) {
                mcWork.result = -1;
                return -1;
            }
            mcScreenStep++;
        } else if (state[1] == 0) {
            mcScreenStep = 0;
            mcScreenState++;
            return 0;
        } else if (state[1] < 0) {
            return mcWork.result = MC_ERR_FAILED;
        }
    case 2:
        if (sceMcSync(1, &state[0], &state[1]) == sceMcExecRun) {
            break;
        }
        if (state[1] == sceMcResNoFormat) {
            return mcWork.result = MC_ERR_UNFORMATTED;
        }
        if (state[1] == sceMcResNoEntry) {
            return mcWork.result = MC_ERR_FAILED;
        }
        if (state[1] == sceMcResFullDevice) {
            return mcWork.result = MC_ERR_FAILED;
        }
        if (state[1] < -0xA) {
            return mcWork.result = MC_ERR_NO_CARD;
        }
        if (state[1] < 0) {
            return mcWork.result = MC_ERR_FAILED;
        }
        mcScreenStep = 0;
        break;
    }
    return 0;
}

/* Looks for a file of the save, of the size it should be. */
s32 mcSaveCheckFile(const char *name, s32 size) {
    s32 state[4];
    s32 r;
    McSaveWork *work = &mcWork;
    s32 port = mcWork.port;

    switch (mcScreenStep) {
    case 0:
        work->result = 0;
        r = sceMcGetDir(port, 0, name, 0, 1, &mcSaveDirEntry);
        if (r == 0) {
            mcScreenStep++;
        }
        if (r < 0) {
            return work->result = MC_ERR_FAILED;
        }
        if (r > 0) {
            return work->result = -1;
        }
    case 1:
        r = sceMcSync(1, &state[0], &state[1]);
        if (r != 0) {
            if (r == 1) {
                mcScreenStep = 0;
                mcScreenState++;
                if (state[1] > 0) {
                    if (size > 0 && mcSaveDirEntry.fileSizeByte != size) {
                        return mcWork.result = MC_ERR_FAILED;
                    }
                } else if (state[1] == sceMcResNoFormat) {
                    return mcWork.result = MC_ERR_UNFORMATTED;
                } else if (state[1] < -0xA) {
                    return mcWork.result = MC_ERR_NO_CARD;
                } else if (state[1] <= 0) {
                    return mcWork.result = MC_ERR_FAILED;
                } else {
                    return MC_ERR_FAILED;
                }
            } else {
                return MC_ERR_FAILED;
            }
        }
        return 0;
    }
    return 0;
}

/* Write a file of the save, a step per call. */
s32 mcSaveWriteFile(const char *name, const void *data, s32 size) {
    s32 cmd;
    s32 result;
    s32 r;
    s32 port = mcWork.port;

    switch (mcScreenStep) {
    case 0:
        mcWork.result = 0;
        r = sceMcOpen(port, 0, name, SCE_CREAT | SCE_RDWR);
        if (r == 0) {
            mcScreenStep++;
        }
        if (r < 0) {
            return mcWork.result = MC_ERR_SAVE;
        }
    case 1:
        if (sceMcSync(1, &cmd, &result) == sceMcExecRun) {
            break;
        }
        if (result == sceMcResNoFormat) {
            return mcWork.result = MC_ERR_UNFORMATTED;
        }
        if (result < -0xA) {
            return mcWork.result = MC_ERR_NO_CARD;
        }
        if (result < 0) {
            return mcWork.result = MC_ERR_SAVE;
        }
        mcWork.fd = result;
        mcScreenStep++;
    case 2:
        r = sceMcWrite(mcWork.fd, data, size);
        if (r == 0) {
            mcScreenStep++;
        }
        if (r < 0) {
            return mcWork.result = MC_ERR_SAVE;
        }
    case 3:
        if (sceMcSync(1, 0, &result) == sceMcExecRun) {
            break;
        }
        if (result == sceMcResNoFormat) {
            mcWork.result = MC_ERR_UNFORMATTED;
        } else if (result == sceMcResFullDevice) {
            mcWork.result = MC_ERR_CARD_FULL;
        } else if (result == sceMcResFailReplace) {
            mcWork.result = MC_ERR_SAVE;
        } else if (result < -0xA) {
            mcWork.result = MC_ERR_NO_CARD;
        } else if (result < 0) {
            mcWork.result = MC_ERR_FAILED;
        }
        mcScreenStep++;
        sceMcClose(mcWork.fd);
    case 4:
        if (sceMcSync(1, 0, &result) == sceMcExecRun) {
            break;
        }
        if (mcWork.result != 0) {
            return mcWork.result;
        }
        if (result == sceMcResNoFormat) {
            return mcWork.result = MC_ERR_UNFORMATTED;
        }
        if (result < -0xA) {
            return mcWork.result = MC_ERR_NO_CARD;
        }
        if (result < 0) {
            return mcWork.result = MC_ERR_FAILED;
        }
        mcWork.fd = 0;
        mcScreenStep = 0;
        mcScreenState++;
        break;
    }
    return 0;
}


/* Read a whole file into a new buffer, a step per call. */
s32 mcSaveLoadIcon(const char *name, void **buffer, s32 *size) {
    s32 sectors;
    s32 r = 0;
    s32 status;

    switch (mcScreenStep) {
    case 0:
        mcWork.result = 0;
        sysChangeDir(STR_003FABE8);
        mcWork.file = sysFileOpen(name, 0);
        if (mcWork.file == 0) {
            return mcWork.result = MC_ERR_SAVE;
        }
        gdFsGetFileSize(mcWork.file, size);
        sectors = (*size + 0x7FF) >> 11;
        *buffer = memAlloc((*size + 0x7FF) / 0x800 << 11);
        if (*buffer == 0) {
            gdFsClose(mcWork.file);
            memFree(*buffer);
            *buffer = 0;
            mcWork.result = MC_ERR_SAVE;
            return MC_ERR_SAVE;
        }
        mcScreenStep++;
    case 1:
        status = gdFsReqRd32(mcWork.file, sectors, *buffer);
        if (status <= 0) {
            gdFsClose(mcWork.file);
            memFree(*buffer);
            *buffer = 0;
            mcWork.result = MC_ERR_SAVE;
            return MC_ERR_SAVE;
        }
        mcScreenStep++;
    case 2:
        r = gdFsGetStat(mcWork.file);
        if (r == GDFS_STAT_READING) {
            r = 0;
        } else {
            if (r == GDFS_STAT_ERROR) {
                memFree(*buffer);
                *buffer = 0;
                mcWork.result = MC_ERR_SAVE;
                r = MC_ERR_SAVE;
            } else {
                r = 0;
            }
            gdFsClose(mcWork.file);
            mcWork.file = 0;
            mcScreenStep = 0;
            mcScreenState++;
        }
        break;
    }
    return r;
}

s32 mcSaveGetCardInfo(s32 port) {
    s32 r;
    s32 cmd, result;

    switch (mcScreenStep) {
    case 0:
        mcWork.result = 0;
        r = sceMcGetInfo(port, 0, &mcPortStatus[port].type, &mcPortStatus[port].free, &mcPortStatus[port].formatted);
        if (r == 0) {
            mcScreenStep++;
        }
        if (r < 0) {
            mcWork.result = MC_ERR_FAILED;
            return MC_ERR_FAILED;
        }
        if (r > 0) {
            mcWork.result = -1;
            return -1;
        }
    case 1:
        r = sceMcSync(1, &cmd, &result);
        if (r != 0) {
            if (r != 1) {
                return 0;
            }
            mcScreenStep = 0;
            mcScreenState++;
            if (result == sceMcResNoFormat) {
                mcResult = MC_ERR_UNFORMATTED;
                return MC_ERR_UNFORMATTED;
            }
        }
    default:
        return 0;
    }
}


/* Run the steps of saving the game, one call of one of them at a time. */
s32 mcSaveStep(void) {
    mcSavePrevState = mcScreenState;
    switch (mcScreenState) {
        case MC_SAVE_MAKE_DIR:
            mcSaveIconData = 0;
            mcSaveError = mcSaveMakeDir();
            mcSaveProgress++;
            break;
        case MC_SAVE_CHECK_ICONSYS:
            mcSaveError = mcSaveCheckFile(STR_003FABF0, sizeof(mcIconSys));
            if (mcSavePrevState != mcScreenState) {
                if (mcSaveError == 0) {
                    mcScreenState = MC_SAVE_CHECK_ICON;
                }
                mcSaveError = 0;
            }
            mcSaveProgress++;
            break;
        case MC_SAVE_WRITE_ICONSYS:
            mcSaveError = mcSaveWriteFile(STR_003FABF0, &mcIconSys, sizeof(mcIconSys));
            break;
        case MC_SAVE_CHECK_ICON:
            mcSaveError = mcSaveCheckFile(mcIconFileName, MC_ICON_FILE_SIZE);
            if (mcSavePrevState != mcScreenState) {
                if (mcSaveError == 0) {
                    mcScreenState = MC_SAVE_SKIP;
                }
                mcSaveError = 0;
            }
            mcSaveProgress++;
            break;
        case MC_SAVE_LOAD_ICON:
            mcSaveError = mcSaveLoadIcon(mcIconFileName, &mcSaveIconData, &mcSaveIconSize);
            break;
        case MC_SAVE_WRITE_ICON:
            mcSaveError = mcSaveWriteFile(mcIconFileName, mcSaveIconData, mcSaveIconSize);
            if (mcSavePrevState != mcScreenState) {
                memFree(mcSaveIconData);
                mcSaveIconData = 0;
            }
            break;
        case MC_SAVE_SKIP:
            mcScreenState = MC_SAVE_WRITE_DATA;
            mcSaveProgress += 3;
            break;
        case MC_SAVE_WRITE_DATA:
            mcSaveError = mcSaveWriteFile(mcWork.name, mcWork.data, mcWork.size);
            mcSaveProgress++;
            break;
        case MC_SAVE_GET_INFO:
            mcSaveError = mcSaveGetCardInfo(mcWork.port);
            mcSaveProgress++;
            break;
        case MC_SAVE_FINISH:
            mcScreenState = MC_SAVE_IDLE;
            mcNotifyComplete(mcWork.port, MC_DONE_MOUNT, 0, 0);
            mcNotifyComplete(mcWork.port, MC_DONE_SAVE, 0, mcWork.size >> 9);
            break;
    }
    mcNotifyProgress(mcWork.port, MC_DONE_SAVE, mcSaveProgress, (mcWork.size / 300) + 0x35);
    if (mcSaveError != 0) {
        if (mcSaveIconData != 0) {
            memFree(mcSaveIconData);
        }
        mcNotifyComplete(mcWork.port, MC_DONE_SAVE, mcSaveError, 0);
        mcScreenState = MC_SAVE_IDLE;
    }
    return mcSaveError;
}
