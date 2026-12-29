/*
 * Memory cards: what is in each port, files' sizes and dates, formatting,
 * reading a save and mounting.
 */
#include "mc.h"

extern s32 mcInitialized;
extern s32 mcGetDiskInfoBusy;

extern sceMcTblGetDir mcFindEntry;

/* a card's blocks, and the value volume date fields the port answers with */
#define MC_CARD_BLOCKS 0x3E7C
#define MC_CARD_BLOCK_SIZE 0x200
#define MC_CARD_UNK30 0x7D1
/* clusters the save library keeps to itself */
#define MC_SYSTEM_CLUSTERS 2

extern void *memset(void *memory, s32 value, u32 size);
extern void *memcpy(void *destination, const void *source, u32 size);
extern char *strcpy(char *destination, const char *source);

void mcStub04C(void) {
}

void mcStub050(void) {
}

void mcStub054(void) {
}

void mcStub058(void) {
}

void mcStub05C(void) {
}

void mcStub060(void) {
}

void mcStub064(void) {
}

void mcStub068(void) {
}

void mcStub06C(void) {
}

void mcStub070(void) {
}

void mcStub074(void) {
}

void mcStub078(void) {
}

void mcStub07C(void) {
}

void mcStub080(void) {
}

void mcStub084(void) {
}

void mcStub088(void) {
}

void mcStub08C(void) {
}

void mcStub090(void) {
}

void mcStub094(void) {
}

void mcStub098(void) {
}

void mcStub09C(void) {
}

void mcStub0A0(void) {
}

void mcStub0A4(void) {
}

void mcStub0A8(void) {
}

void mcStub0AC(void) {
}

void mcStub0B0(void) {
}

void mcStub0B4(void) {
}

void mcStub0B8(void) {
}

void mcStub0BC(void) {
}

void mcStub0C0(void) {
}

void mcStub0C4(void) {
}

void mcStub0C8(void) {
}

void mcStub0CC(void) {
}

void mcStub0D0(void) {
}

void mcStub0D4(void) {
}

void mcStub0D8(void) {
}

void mcStub0DC(void) {
}

void mcStub0E0(void) {
}

void mcStub0E4(void) {
}

void mcStub0E8(void) {
}

void mcStub0EC(void) {
}

void mcStub0F0(void) {
}

void mcStub0F4(void) {
}

void mcStub0F8(void) {
}

void mcStub0FC(void) {
}

void mcStub100(void) {
}

void mcStub104(void) {
}

void mcStub108(void) {
}

void mcStub10C(void) {
}

void mcStub110(void) {
}

void mcStub114(void) {
}

void mcStub118(void) {
}

void mcStub11C(void) {
}

void mcStub120(void) {
}

void mcStub124(void) {
}

/* Waits for the running command, seeing to what it did. */
void mcSyncWait(void) {
    s32 command;
    s32 done;
    s32 result;

    while ((result = sceMcSync(0, &command, &done)) >= 0) {
        mcOnSyncResult(0, result, command, done);
        if (sceMcSync(1, &command, &done) < 0) {
            break;
        }
    }
}

s32 mcPortOfDrive(s32 drive) {
    switch (drive) {
    case 0:
        return 0;
    case 1:
        return 1;
    default:
        return -1;
    }
}


/* the header of a save image, with its data after it */
s32 mcAnalyzeSaveImage(McSaveHeader *header, McSaveHeader *image) {
    *header = *image;
    header->data = image + 1;
    return 0;
}

u32 mcCalcSaveSize(s32 icons, s32 eyecatch, s32 size) {
    return (u32)(size + 0x25F) >> 9;
}

void mcStub130(void) {
}

void mcStub134(void) {
}

void mcDeleteFile(void) {
}

void mcStub13C(void) {
}

void mcStub140(void) {
}

s32 mcCheckSync(void) {
    s32 command;
    s32 result;

    return (sceMcSync(0, &command, &result) != 0) ? 0 : -1;
}

void mcStub148(void) {
}

void mcStub14C(void) {
}

void mcStub150(void) {
}

void mcStub154(void) {
}

void mcStub158(void) {
}

s32 mcFormatStart(s32 drive) {
    s32 result;

    mcSyncWait();
    mcCurrentDrive = drive;
    result = sceMcFormat(drive, 0);
    if (result != 0) {
        result = -1;
        mcNotifyComplete(drive, MC_DONE_FORMAT, -1, 0);
    }
    return result;
}

void mcStub160(void) {
}

/* what a card with `free` clusters free holds */
inline static void mcFillDiskInfo(CardDiskInfo *info, s32 free) {
    info->unk0 = 0;
    info->cardClusters = MC_CARD_BLOCKS;
    if (free > MC_SYSTEM_CLUSTERS) {
        info->roomClusters = (free - MC_SYSTEM_CLUSTERS) * 2;
    } else {
        info->roomClusters = 0;
    }
    info->totalClusters = info->cardClusters;
    info->freeClusters = info->roomClusters;
    info->unk28 = 0;
    info->unk2A = 0;
    info->unk2C = MC_CARD_BLOCK_SIZE;
    info->unk2E = 0;
    info->unk30 = MC_CARD_UNK30;
    info->unk32 = 1;
    info->unk33 = 1;
    info->unk34 = 0;
    info->unk35 = 0;
    info->unk36 = 0;
    info->unk37 = 0;
}

s32 mcGetDiskInfo(s32 slot, CardDiskInfo *info) {
    s32 type, free, format, cmd, result;
    McPortStatus *card;
    s32 port;
    s32 changed;
    s32 r;
    s32 ret;
    s32 space;
        if (mcGetDiskInfoBusy == 0) {
        mcGetDiskInfoBusy = 1;
        port = mcPortOfDrive(slot);
        changed = 0;
        memset(info, 0, sizeof(*info));
        cmd = sceMcFuncNoCardInfo;
        type = mcPortStatus[port].type;
        free = mcPortStatus[port].free;
        format = mcPortStatus[port].formatted;
        if ((type != sceMcTypePS2) || (mcPortStatus[port].recheck != 0)) {
            mcPortStatus[port].recheck = 0;
            mcSyncWait();
            while (1) {
                r = sceMcGetInfo(port, 0, &type, &free, &format);
                if (r == (-1)) {
                    mcGetDiskInfoBusy = 0;
                    return MC_ERR_NO_CARD;
                }
                if (r == 0) {
                    break;
                }
                if (r > 0) {
                    mcGetDiskInfoBusy = 0;
                    return -1;
                }
            }
            if (sceMcSync(0, &cmd, &result) == sceMcExecFinish) {
                switch (result) {
                    case sceMcResNoFormat:
                    case sceMcResChangedCard:
                        changed = 1;
                    case sceMcResSucceed:
                        if (mcPortStatus[port].type == sceMcTypeNoCard) {
                            if (type == sceMcTypePS2) {
                                changed = 1;
                            }
                        }
                        break;
                    default:
                        if (mcPortStatus[port].lastType == sceMcTypePS2) {
                            if (type == sceMcTypeNoCard) {
                                mcNotifyComplete(slot, MC_DONE_REMOVED, 0, 0);
                            }
                        }
                        break;
                }
                mcPortStatus[port].lastType = type;
                mcPortStatus[port].type = type;
                mcPortStatus[port].free = free;
                mcPortStatus[port].formatted = format;
                if (type == sceMcTypePS2) {
                    mcNotifyComplete(slot, MC_DONE_DETECT, MC_DETECT, 0);
                }
                if (changed) {
                    if (format != 0) {
                        mcNotifyComplete(slot, MC_DONE_DETECT, MC_DETECT, 0);
                        mcNotifyComplete(slot, MC_DONE_MOUNT, 0, 0);
                    } else {
                        mcNotifyComplete(slot, MC_DONE_DETECT, MC_DETECT, 0);
                        mcNotifyComplete(slot, MC_DONE_MOUNT, MC_ERR_UNFORMATTED, 0);
                    }
                }
            }
        }
        if (cmd == sceMcFuncNoCardInfo) {
            if (type == sceMcTypePS2) {
                /* mcFillDiskInfo, written out: the inline function computes the
                 * free blocks differently */
                info->unk0 = 0;
                info->cardClusters = MC_CARD_BLOCKS;
                space = (free > MC_SYSTEM_CLUSTERS) ? (free - MC_SYSTEM_CLUSTERS) * 2 : 0;
                info->roomClusters = space;
                info->totalClusters = info->cardClusters;
                info->freeClusters = space;
                info->unk28 = 0;
                info->unk2A = 0;
                info->unk2C = MC_CARD_BLOCK_SIZE;
                info->unk2E = 0;
                info->unk30 = MC_CARD_UNK30;
                info->unk32 = 1;
                info->unk33 = 1;
                info->unk34 = 0;
                info->unk35 = 0;
                info->unk36 = 0;
                info->unk37 = 0;
                if (type == sceMcTypePS2) {
                    ret = (format != 0) ? 0 : MC_ERR_UNFORMATTED;
                } else {
                    ret = MC_ERR_NO_CARD;
                }
            } else {
                ret = MC_ERR_NO_CARD;
            }
        } else {
            ret = MC_ERR_NO_CARD;
        }
        mcGetDiskInfoBusy = 0;
        return ret;
    }
    {
        s32 type;
        s32 free;
        s32 format;
        s32 port = mcPortOfDrive(slot);
        memset(info, 0, sizeof(*info));
        type = mcPortStatus[port].type;
        free = mcPortStatus[port].free;
        format = mcPortStatus[port].formatted;
        if (type == sceMcTypePS2) {
            mcFillDiskInfo(info, free);
            return (format != 0) ? (0) : (MC_ERR_UNFORMATTED);
        }
    }
    return MC_ERR_NO_CARD;
}

s32 mcGetFileInfo(s32 slot, const char *name, McFileInfo *info) {
    char path[32];
    s32 cmd;
    s32 result;
    s32 port;
    s32 status;
    path[0] = '/';
    strcpy(&path[1], name);
    port = mcPortOfDrive(slot);
    mcSyncWait();
    status = sceMcChdir(port, 0, path, 0);
    if (status < 0) {
        return MC_ERR_FAILED;
    }
    if (status != 0) {
        return -1;
    }
    sceMcSync(0, &cmd, &result);
    if (result == sceMcResNoFormat) {
        return MC_ERR_UNFORMATTED;
    }
    if (result == sceMcResNoEntry) {
        return MC_ERR_FAILED;
    }
    if (result < (-10)) {
        return MC_ERR_NO_CARD;
    }
    status = sceMcGetDir(port, 0, name, 0, 1, &mcDirEntry);
    if (status < 0) {
        return MC_ERR_FAILED;
    }
    if (status != 0) {
        return -1;
    }
    sceMcSync(0, &cmd, &result);
    if (result == 0) {
        return MC_ERR_FAILED;
    }
    if (result == 1) {
        info->blocks = (mcDirEntry.fileSizeByte + 0x1FF) >> 9;
        info->fileSize = mcDirEntry.fileSizeByte;
        info->type = 0;
        info->copyFlag = 0;
        info->headerOffset = 0;
        info->year = mcDirEntry.modify.year;
        info->month = mcDirEntry.modify.month;
        info->day = mcDirEntry.modify.day;
        info->hour = mcDirEntry.modify.hour;
        info->minute = mcDirEntry.modify.min;
        info->second = mcDirEntry.modify.sec;
        info->dayOfWeek = 0;
        return 0;
    }
    if (result == sceMcResNoFormat) {
        return MC_ERR_UNFORMATTED;
    }
    if (result < (-10)) {
        return MC_ERR_NO_CARD;
    }
    return MC_ERR_FAILED;
}

/* The file's size in clusters. */
u16 mcGetFileSize(s32 drive, const char *name) {
    McFileInfo info;

    mcSyncWait();
    if (!mcGetFileInfo(drive, name, &info)) {
        return info.blocks;
    }
    /* no value on failure */
}

void mcStub170(void) {
}

void mcStub174(void) {
}

/* Starts libmc and looks at both ports; later calls have them looked at again. */
s32 mcInit(s32 a, s32 b, s32 c, void (*idle)(void)) {
    u8 info[0x40]; /* a CardDiskInfo, with room to spare */
    if (mcInitialized == 0) {
        memset(mcPortStatus, 0, sizeof(mcPortStatus));
        if (sceMcInit() != 0) {
            return -0x100;
        }
        if (idle != 0) {
            idle();
        }
        mcGetDiskInfo(0, (CardDiskInfo *)info);
        mcGetDiskInfo(1, (CardDiskInfo *)info);
        mcInitialized = 1;
        return 0;
    }
    if (idle != 0) {
        idle();
    }
    mcPortStatus[0].recheck = -1;
    mcPortStatus[0].lastType = mcPortStatus[0].type;
    mcGetDiskInfo(0, (CardDiskInfo *)info);
    mcPortStatus[1].recheck = -1;
    mcPortStatus[1].lastType = mcPortStatus[1].type;
    mcPortStatus[0].recheck = 0;
    mcGetDiskInfo(1, (CardDiskInfo *)info);
    mcPortStatus[1].recheck = 0;
    return 0;
}

s32 mcFindFile(s32 drive, const char *name) {
    s32 r;
    s32 cmd;
    s32 result;

    r = sceMcGetDir(drive, 0, name, 0, 1, &mcFindEntry);
    if (r < 0) {
        return MC_ERR_FAILED;
    }
    if (r != 0) {
        return -1;
    }
    sceMcSync(0, &cmd, &result);
    if (result == 0) {
        return MC_ERR_FAILED;
    }
    if (result == 1) {
        return 0;
    }
    if (result == sceMcResNoFormat) {
        return MC_ERR_UNFORMATTED;
    }
    if (result <= -0xB) {
        return MC_ERR_NO_CARD;
    }
    return MC_ERR_FAILED;
}

void mcStub180(void) {
}

void mcStub184(void) {
}

/* Open a file of the save and start reading it. */
s32 mcReadStart(s32 slot, const char *name, void *buffer, s32 sectors) {
    s32 cmd;
    s32 result;
    s32 port = mcPortOfDrive(slot);
    s32 fd;
    s32 size;
    do {
        if (sceMcOpen(port, 0, name, SCE_RDONLY) == 0) {
            break;
        }
        sceMcSync(0, &cmd, &result);
    } while (1);
    sceMcSync(0, &cmd, &result);
    if (cmd == 2) {
        fd = result;
        size = sectors << 9;
        if (sceMcRead(fd, buffer, size) != 0) {
            if (sceMcClose(fd) == 0) {
                sceMcSync(0, &cmd, &result);
            }
            return -1;
        }
        mcCurrentDrive = slot;
        mcReadFd = fd;
        mcReadSize = size;
        return 0;
    }
    return -1;
}

void mcStub18C(void) {
}

/* Lay a save file out in a buffer: the header, then its data. */
u32 mcMakeSaveImage(McSaveHeader *out, McSaveHeader *head) {
    *out++ = *head;
    memcpy(out, head->data, head->size);
    return (head->size + 0x25F) >> 9;
}

void mcStub194(void) {
}

/* Tells the callback what mounting the port's card came to. */
s32 mcMount(s32 port) {
    s32 result = MC_ERR_NO_CARD;

    if (mcPortStatus[port].type == sceMcTypePS2) {
        if (mcPortStatus[port].formatted != 0) {
            mcNotifyComplete(port, MC_DONE_DETECT, MC_DETECT, 0);
            mcNotifyComplete(port, MC_DONE_MOUNT, 0, 0);
            return 0;
        }
        mcNotifyComplete(port, MC_DONE_DETECT, MC_DETECT, 0);
        mcNotifyComplete(port, MC_DONE_MOUNT, MC_ERR_UNFORMATTED, 0);
        result = MC_ERR_UNFORMATTED;
        return result;
    }
    return result;
}
