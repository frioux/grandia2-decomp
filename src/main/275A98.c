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

s32 fsStartTransfer(u32 handle, u8 *destination, s32 sectors) {
    IopStatus *iop;
    u8 *source;
    s32 elapsed;
    s32 count;
    s32 bytes;

    if (handle >= 4 || sndStrmFetchSlot >= 0) {
        return -2;
    }
    if (fsTransferDone() == 0) {
        return -0xF;
    }
    iop = sndIopStatus;
    if (sndIopWaitSeq != 0) {
        elapsed = iop->count - sndIopWaitSeq;
        if (elapsed < -0x7FFF) {
            elapsed += 0x10000;
        }
        if ((u32)elapsed > 0x7FFF) {
            return -0xA;
        }
    }
    if (iop->files[handle].ready < sectors) {
        return -0xD;
    }
    if (sectors <= 0) {
        return -4;
    }
    source = iop->files[handle].buffer + (iop->files[handle].readAt << 11);
    count = iop->files[handle].capacity - iop->files[handle].readAt;
    if (count < sectors) {
        bytes = count << 11;
        sndStrmFetchWrapped = 1;
        sndStrmFetchRemain = sectors - count;
        sndStrmFetchDst2 = destination + bytes;
        sndStrmFetchCount = count;
    } else {
        count = sectors;
        sndStrmFetchWrapped = 0;
        sndStrmFetchCount = count;
        bytes = count << 11;
        sndStrmFetchRemain = 0;
        sndStrmFetchDst2 = 0;
    }
    if (fsFetch(source, destination, bytes) != 0) {
        return -0x100;
    }
    sndStrmFetchSlot = handle;
    return 0;
}
