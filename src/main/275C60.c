#include "fs.h"
/* G: 8 */

extern IopStatus *sndIopStatus;
extern s16 sndIopCmdSeq; /* next command sequence number */
extern s8 sndStrmFetchWrapped; /* the transfer wraps round the IOP's ring */
extern s32 sndStrmFetchSlot;
extern s16 sndIopWaitSeq;
extern s16 sndStrmUploadSeq;
extern s16 sndStrmUploadDmaId; /* DMA id of the data being written */
extern s32 sndStrmUploadSlot;
extern s32 sndStrmUploadCount;
extern s32 sndStrmUploadRemain;
extern s32 sndStrmUploadLastOfs;
extern u8 *sndStrmFetchDst2;
extern u8 *sndStrmUploadSrc2;
extern s32 sndStrmFetchCount;
extern s32 sndStrmFetchRemain;
extern SifDmaTransfer sndStrmUploadDmaDesc;

extern s32 iopCommand(s16 command, s32 a, s32 b, s32 c);
extern void iopUpdate(void);
extern s32 SifSetDma(SifDmaTransfer *transfer, s32 count);
extern s32 SifDmaStat(s32 id);
extern s32 fsFetch(u8 *source, u8 *destination, s32 size);
extern s32 fsTransferDone(void);
extern s32 fsPumpWrite(void);

s32 func_00275C60(void) {
    return -0x2;
}

/* gives the IOP back sectors without copying them */
s32 fsSkip(u32 handle, s32 sectors) {
    if (handle >= 4) {
        return -2;
    }
    if (sndIopStatus->files[handle].ready < sectors) {
        sectors = sndIopStatus->files[handle].ready;
    }
    iopCommand(0x110, handle, sectors, 0);
    return sectors;
}

/* 1 while the copy is running, 2 when the second part of a wrapped one starts,
   0 when done */
s32 fsPumpTransfer(u32 handle) {
    s32 i;

    if (handle >= 4) {
        return -2;
    }
    if (handle != sndStrmFetchSlot) {
        return -8;
    }
    if (fsTransferDone() != 1) {
        return 1;
    }
    if (sndStrmFetchWrapped != 0) {
        sndIopWaitSeq = sndIopCmdSeq;
        while (iopCommand(0x110, sndStrmFetchSlot, sndStrmFetchCount, 1) == 0) {
            iopUpdate();
            for (i = 399; --i >= 0;) {
            }
        }
        if (fsFetch(sndIopStatus->files[handle].buffer, sndStrmFetchDst2, sndStrmFetchRemain << 11) != 0) {
            return -0x101;
        }
        sndStrmFetchWrapped = 0;
        sndStrmFetchCount = sndStrmFetchRemain;
        return 2;
    }
    sndIopWaitSeq = sndIopCmdSeq;
    while (iopCommand(0x110, sndStrmFetchSlot, sndStrmFetchCount, 0) == 0) {
        iopUpdate();
        for (i = 399; --i >= 0;) {
        }
    }
    sndStrmFetchSlot = -0x10;
    return 0;
}
