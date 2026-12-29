/*
 * Memory cards: what is in each port, files' sizes and dates, formatting,
 * reading a save and mounting.
 */
#include "mc.h"

extern s32 mcInitialized;
extern s32 mcGetDiskInfoBusy;

extern sceMcTblGetDir D_40A240;

/* a card's blocks, and the value volume date fields the port answers with */
#define MC_CARD_BLOCKS 0x3E7C
#define MC_CARD_BLOCK_SIZE 0x200
#define MC_CARD_UNK30 0x7D1
/* clusters the save library keeps to itself */
#define MC_SYSTEM_CLUSTERS 2

extern void *memset(void *memory, s32 value, u32 size);
extern void *memcpy(void *destination, const void *source, u32 size);
extern char *strcpy(char *destination, const char *source);

void func_002526D0(void) {
}

void func_002526D8(void) {
}

void func_002526E0(void) {
}

void func_002526E8(void) {
}

void func_002526F0(void) {
}

void func_002526F8(void) {
}

void func_00252700(void) {
}

void func_00252708(void) {
}

void func_00252710(void) {
}

void func_00252718(void) {
}

void func_00252720(void) {
}

void func_00252728(void) {
}

void func_00252730(void) {
}

void func_00252738(void) {
}

void func_00252740(void) {
}

void func_00252748(void) {
}

void func_00252750(void) {
}

void func_00252758(void) {
}

void func_00252760(void) {
}

void func_00252768(void) {
}

void func_00252770(void) {
}

void func_00252778(void) {
}

void func_00252780(void) {
}

void func_00252788(void) {
}

void func_00252790(void) {
}

void func_00252798(void) {
}

void func_002527A0(void) {
}

void func_002527A8(void) {
}

void func_002527B0(void) {
}

void func_002527B8(void) {
}

void func_002527C0(void) {
}

void func_002527C8(void) {
}

void func_002527D0(void) {
}

void func_002527D8(void) {
}

void func_002527E0(void) {
}

void func_002527E8(void) {
}

void func_002527F0(void) {
}

void func_002527F8(void) {
}

void func_00252800(void) {
}

void func_00252808(void) {
}

void func_00252810(void) {
}

void func_00252818(void) {
}

void func_00252820(void) {
}

void func_00252828(void) {
}

void func_00252830(void) {
}

void func_00252838(void) {
}

void func_00252840(void) {
}

void func_00252848(void) {
}

void func_00252850(void) {
}

void func_00252858(void) {
}

void func_00252860(void) {
}

void func_00252868(void) {
}

void func_00252870(void) {
}

void func_00252878(void) {
}

void func_00252880(void) {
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

void func_002529E8(void) {
}

void func_002529F0(void) {
}

void mcDeleteFile(void) {
}

void func_00252A00(void) {
}

void func_00252A08(void) {
}

s32 mcCheckSync(void) {
    s32 command;
    s32 result;

    return (sceMcSync(0, &command, &result) != 0) ? 0 : -1;
}

void func_00252A40(void) {
}

void func_00252A48(void) {
}

void func_00252A50(void) {
}

void func_00252A58(void) {
}

void func_00252A60(void) {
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

void func_00252AD0(void) {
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

void func_002530D0(void) {
}

void func_002530D8(void) {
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

    r = sceMcGetDir(drive, 0, name, 0, 1, &D_40A240);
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

void func_00253258(void) {
}

void func_00253260(void) {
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

void func_00253378(void) {
}

/* Lay a save file out in a buffer: the header, then its data. */
u32 mcMakeSaveImage(McSaveHeader *out, McSaveHeader *head) {
    *out++ = *head;
    memcpy(out, head->data, head->size);
    return (head->size + 0x25F) >> 9;
}

void func_00253470(void) {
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
