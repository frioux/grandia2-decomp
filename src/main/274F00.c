#include "common.h"
/* G: 8 */

/* The link to the sound driver on the IOP: a queue of commands sent by DMA,
   and a status block fetched back the other way. */

typedef struct {
    s16 sequence;
    s16 command;
    s32 a;
    s32 b;
    s32 c;
} IopCommand; /* size 0x10 */

typedef struct {
    u8 pad0[0xC];
    s16 acknowledged; /* sequence number of the last batch the IOP took */
    s16 count;
} IopStatus;

typedef struct {
    u32 source;
    u32 destination;
    s32 size;
    s32 mode;
} SifDmaTransfer;

extern s32 sceSifLoadModule(const char *path, s32 args, void *argp);
extern s32 SifDmaStat(s32 id);
extern s32 SifSetDma(SifDmaTransfer *transfer, s32 count);
extern void FlushCache(s32 mode);
extern s32 sceSifCheckStatRpc(void *client);
extern s32 sceSifGetOtherData(void *receive, void *source, void *destination, s32 size, s32 mode);

extern IopStatus *D_004017A0;
extern s8 D_00401780; /* a status fetch is in flight */
extern s8 D_00401782; /* a command batch has been sent */
extern s8 D_00401783; /* the queued batch holds a file name */
extern s16 D_00401784; /* next sequence number */
extern s16 D_00401786; /* DMA id of the batch */
extern s32 D_00401788; /* commands queued */
extern s8 D_00401798; /* queue lock */
extern s32 *D_0040179C; /* configuration block the IOP driver wrote */
extern void *D_004017A4; /* status block in IOP memory */
extern s32 D_004017A8; /* command buffer in IOP memory */
extern s16 D_004017B0; /* sequence number of the batch */
extern IopCommand *D_004017B4; /* the queue */
extern u8 D_00DBD080[0x40];
extern SifDmaTransfer D_00DBD0C0;

s32 func_00274F00(void) {
    return (s32)D_004017A0 + 0x58;
}

void iopLoadModule(const char *path) {
    s32 i;

    while (sceSifLoadModule(path, 0, 0) < 0) {
        for (i = 0x400000; --i != 0;) {
        }
    }
    for (i = 0x100000; --i != 0;) {
    }
}

s32 iopDmaDone(void) {
    if (D_00401782 != 0 && SifDmaStat(D_00401786) >= 0) {
        return 0;
    }
    return 1;
}

s32 iopCommand(s16 command, s32 a, s32 b, s32 c) {
    IopCommand *queue;
    s32 count;

    if (D_00401798 != 0) {
        return 0;
    }
    if (D_00401788 >= 23) {
        return 0;
    }
    D_00401798 = 1;
    queue = D_004017B4;
    count = D_00401788;
    queue[count].sequence = D_00401784;
    queue[count].command = command;
    queue[count].a = a;
    queue[count].b = b;
    queue[count].c = c;
    count++;
    queue[count].command = 0;
    D_00401788 = count;
    if (++D_00401784 == 0) {
        D_00401784 = 1;
    }
    D_00401798 = 0;
    return 1;
}

s32 iopSendCommands(void) {
    if (D_00401782 == 1 && D_004017A0->acknowledged != D_004017B0) {
        return 0;
    }
    if (D_00401788 <= 0) {
        return 0;
    }
    FlushCache(0);
    D_00DBD0C0.source = (u32)D_004017B4;
    D_00DBD0C0.destination = D_004017A8;
    D_00DBD0C0.size = 0x200;
    D_00401782 = 0;
    D_00DBD0C0.mode = 0;
    if ((D_00401786 = SifSetDma(&D_00DBD0C0, 1)) != 0) {
        D_00401788 = 0;
        D_004017B0 = D_004017B4->sequence;
        D_00401782 = 1;
        D_00401783 = 0;
        return 1;
    }
    return 0;
}

s32 iopStatusReady(void) {
    if (D_00401780 != 0 && sceSifCheckStatRpc(D_00DBD080) != 0) {
        return 0;
    }
    return 1;
}

s32 iopFetchStatus(void) {
    s32 result;

    result = sceSifGetOtherData(D_00DBD080, D_004017A4, (void *)0x107100, D_0040179C[2], 1);
    if (result == 0) {
        D_00401780 = 1;
    } else {
        D_00401780 = 0;
    }
    return result;
}

void iopDelay(void) {
    s32 i;

    for (i = 0x120000; --i != 0;) {
    }
}
