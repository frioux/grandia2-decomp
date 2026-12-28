#include "fs.h"
/* G: 8 */

extern IopStatus *sndIopStatus;
extern s32 sndStrmFetchSlot;
extern s32 sndFsDirStackDepth;
extern void *sndFsCurDir; /* current directory */
extern void *sndFsDirStack[7];
extern FsHandle sndStrmSlots[];
extern char sndStrmLastName[];

extern s32 fsFind(char *path, FsInfo *info);
extern s32 fsAvailable(s32 handle, void *info);
extern s32 iopCommand(s16 command, s32 a, s32 b, s32 c);
extern s32 fsStartTransfer(u32 handle, u8 *destination, s32 sectors);
extern s32 fsPumpTransfer(u32 handle);
extern s32 fsTransferDone(void);
extern s32 fsFetch(u8 *source, u8 *destination, s32 size);
extern u8 sndStrmFetchWrapped;
extern s16 sndIopWaitSeq;
extern u8 *sndStrmFetchDst2;
extern s32 sndStrmFetchCount;
extern s32 sndStrmFetchRemain;

s32 fsTell(u32 handle) {
    if (handle >= 4) {
        return -2;
    }
    if (sndStrmSlots[handle].busy != 0) {
        return sndStrmSlots[handle].position;
    }
    return -2;
}

s32 fsClose(u32 handle) {
    if (handle < 4 && sndStrmSlots[handle].busy != 0) {
        if (iopCommand(0x120, handle, 0, 0) == 0) {
            return -1;
        }
        sndStrmSlots[handle].size = 0;
        sndStrmSlots[handle].busy = 0;
        sndStrmFetchSlot = -0x10;
        return fsAvailable(handle, 0);
    }
    return -2;
}

s32 fsSeek(u32 handle, s32 sector) {
    if (handle >= 4) {
        return -2;
    }
    if (sndStrmSlots[handle].busy != 0) {
        if (sndStrmSlots[handle].size < sector << 11) {
            return -4;
        }
        sndStrmSlots[handle].position = sector;
        return sector;
    }
    return -2;
}

/* asks the IOP to read the next sectors into its buffer */
s32 fsRead(u32 handle, s32 sectors) {
    if (handle >= 4) {
        return -2;
    }
    if (sectors <= 0) {
        return -4;
    }
    if (sndStrmSlots[handle].busy == 0) {
        return -2;
    }
    if (sndStrmSlots[handle].size + 0x800 < (sndStrmSlots[handle].position + sectors) << 11) {
        return -4;
    }
    if (sndIopStatus->files[handle].state >= 2) {
        return -7;
    }
    if (iopCommand(0x101, handle, sndStrmSlots[handle].lba + sndStrmSlots[handle].position, sectors) == 0) {
        return -6;
    }
    sndStrmSlots[handle].position += sectors;
    return 0;
}

/* gives the IOP time before asking again */
static __inline__ void fsSpin(s32 loops) {
    s32 i;

    for (i = 0; i <= loops; i++) {
    }
}

s32 fsTransfer(s32 handle, u8 *destination, s32 sectors) {
    s32 result;

    result = fsStartTransfer(handle, destination, sectors);
    if (result >= 0) {
        for (;;) {
            fsSpin(0x9FFF);
            result = fsPumpTransfer(handle);
            if (result <= 0) {
                return result > -1 ? sectors : result;
            }
        }
    }
    return result;
}
