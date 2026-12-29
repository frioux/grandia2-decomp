#include "common.h"

typedef struct {
    s32 port;
    char path[0x54];
    s32 fd;
    void *file;
    s32 result;
} McWork;
typedef struct {
    u8 unk0[0x10];
    s32 size;
} McFile;
extern s32 sceMcGetDir(s32, s32, const char *, u32, s32, void *);
extern s32 sceMcSync(s32, s32 *, s32 *);
extern s32 mcScreenState;
extern s32 mcScreenStep;
extern McWork mcWork;
extern McFile mcSaveDirEntry;
extern s32 sceMcOpen(s32, s32, const char *, s32);
extern s32 sceMcWrite(s32, const void *, s32);
extern s32 sceMcClose(s32);

s32 mcSaveCheckFile(const char *name, s32 size) {
    s32 state[4];
    s32 r;
    McWork *work = &mcWork;
    s32 port = mcWork.port;

    switch (mcScreenStep) {
    case 0:
        work->result = 0;
        r = sceMcGetDir(port, 0, name, 0, 1, &mcSaveDirEntry);
        if (r == 0) {
            mcScreenStep++;
        }
        if (r < 0) {
            return work->result = -0xFB;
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
                    if (size > 0 && mcSaveDirEntry.size != size) {
                        return mcWork.result = -0xFB;
                    }
                } else if (state[1] == -2) {
                    return mcWork.result = -0xFD;
                } else if (state[1] < -0xA) {
                    return mcWork.result = -0xFF;
                } else if (state[1] <= 0) {
                    return mcWork.result = -0xFB;
                } else {
                    return -0xFB;
                }
            } else {
                return -0xFB;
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
        r = sceMcOpen(port, 0, name, 0x203);
        if (r == 0) {
            mcScreenStep++;
        }
        if (r < 0) {
            return mcWork.result = -0xF8;
        }
    case 1:
        if (sceMcSync(1, &cmd, &result) == 0) {
            break;
        }
        if (result == -2) {
            return mcWork.result = -0xFD;
        }
        if (result < -0xA) {
            return mcWork.result = -0xFF;
        }
        if (result < 0) {
            return mcWork.result = -0xF8;
        }
        mcWork.fd = result;
        mcScreenStep++;
    case 2:
        r = sceMcWrite(mcWork.fd, data, size);
        if (r == 0) {
            mcScreenStep++;
        }
        if (r < 0) {
            return mcWork.result = -0xF8;
        }
    case 3:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }
        if (result == -2) {
            mcWork.result = -0xFD;
        } else if (result == -3) {
            mcWork.result = -0xFC;
        } else if (result == -8) {
            mcWork.result = -0xF8;
        } else if (result < -0xA) {
            mcWork.result = -0xFF;
        } else if (result < 0) {
            mcWork.result = -0xFB;
        }
        mcScreenStep++;
        sceMcClose(mcWork.fd);
    case 4:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }
        if (mcWork.result != 0) {
            return mcWork.result;
        }
        if (result == -2) {
            return mcWork.result = -0xFD;
        }
        if (result < -0xA) {
            return mcWork.result = -0xFF;
        }
        if (result < 0) {
            return mcWork.result = -0xFB;
        }
        mcWork.fd = 0;
        mcScreenStep = 0;
        mcScreenState++;
        break;
    }
    return 0;
}

extern char D_003FABE8[];
extern void sysChangeDir(const char *);
extern void *sysFileOpen(const char *, s32);
extern void gdFsGetFileSize(void *, s32 *);
extern s32 gdFsGetStat(void *);
extern s32 gdFsReqRd32(void *, s32, void *);
extern void gdFsClose(void *);
extern void *memAlloc(s32);
extern void memFree(void *);

/* Read a whole file into a new buffer, a step per call. */
s32 mcSaveLoadIcon(const char *name, void **buffer, s32 *size) {
    s32 sectors;
    s32 r = 0;
    s32 status;

    switch (mcScreenStep) {
    case 0:
        mcWork.result = 0;
        sysChangeDir(D_003FABE8);
        mcWork.file = sysFileOpen(name, 0);
        if (mcWork.file == 0) {
            return mcWork.result = -0xF8;
        }
        gdFsGetFileSize(mcWork.file, size);
        sectors = (*size + 0x7FF) >> 11;
        *buffer = memAlloc((*size + 0x7FF) / 0x800 << 11);
        if (*buffer == 0) {
            gdFsClose(mcWork.file);
            memFree(*buffer);
            *buffer = 0;
            mcWork.result = -0xF8;
            return -0xF8;
        }
        mcScreenStep++;
    case 1:
        status = gdFsReqRd32(mcWork.file, sectors, *buffer);
        if (status <= 0) {
            gdFsClose(mcWork.file);
            memFree(*buffer);
            *buffer = 0;
            mcWork.result = -0xF8;
            return -0xF8;
        }
        mcScreenStep++;
    case 2:
        r = gdFsGetStat(mcWork.file);
        if (r == 2) {
            r = 0;
        } else {
            if (r == 5) {
                memFree(*buffer);
                *buffer = 0;
                mcWork.result = -0xF8;
                r = -0xF8;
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
