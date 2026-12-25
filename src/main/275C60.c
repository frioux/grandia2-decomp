#include "fs.h"
/* G: 8 */

extern IopStatus *D_004017A0;
extern s16 D_00401784; /* next command sequence number */
extern s8 D_004017B9; /* the transfer wraps round the IOP's ring */
extern s32 D_004017BC;
extern s16 D_004017C0;
extern s16 D_004017C2;
extern s16 D_004017C4; /* DMA id of the data being written */
extern s32 D_004017C8;
extern s32 D_004017CC;
extern s32 D_004017D0;
extern s32 D_004017D4;
extern u8 *D_004017DC;
extern u8 *D_004017E0;
extern s32 D_004017E4;
extern s32 D_004017E8;
extern SifDmaTransfer D_003F2BA0;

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
    if (D_004017A0->files[handle].ready < sectors) {
        sectors = D_004017A0->files[handle].ready;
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
    if (handle != D_004017BC) {
        return -8;
    }
    if (fsTransferDone() != 1) {
        return 1;
    }
    if (D_004017B9 != 0) {
        D_004017C0 = D_00401784;
        while (iopCommand(0x110, D_004017BC, D_004017E4, 1) == 0) {
            iopUpdate();
            for (i = 399; --i >= 0;) {
            }
        }
        if (fsFetch(D_004017A0->files[handle].buffer, D_004017DC, D_004017E8 << 11) != 0) {
            return -0x101;
        }
        D_004017B9 = 0;
        D_004017E4 = D_004017E8;
        return 2;
    }
    D_004017C0 = D_00401784;
    while (iopCommand(0x110, D_004017BC, D_004017E4, 0) == 0) {
        iopUpdate();
        for (i = 399; --i >= 0;) {
        }
    }
    D_004017BC = -0x10;
    return 0;
}
