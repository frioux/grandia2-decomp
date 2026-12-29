#include "fs.h"
/* G: 8 */

/* The link to the sound driver on the IOP: a queue of commands sent by DMA,
   and a status block fetched back the other way. */

extern void iopUpdate(void);
extern s32 sceSifLoadModule(const char *path, s32 args, void *argp);
extern s32 SifDmaStat(s32 id);
extern s32 SifSetDma(SifDmaTransfer *transfer, s32 count);
extern void FlushCache(s32 mode);
extern s32 sceSifCheckStatRpc(void *client);
extern s32 sceSifGetOtherData(void *receive, void *source, void *destination, s32 size, s32 mode);

extern IopStatus *sndIopStatus;
extern s8 sndIopStatusRecvBusy; /* a status fetch is in flight */
extern s8 sndIopCmdDmaBusy; /* a command batch has been sent */
extern s8 sndIopStringCmdPending; /* the queued batch holds a file name */
extern s16 sndIopCmdSeq; /* next sequence number */
extern s16 sndIopCmdDmaId; /* DMA id of the batch */
extern s32 sndIopCmdCount; /* commands queued */
extern s8 sndIopCmdLock; /* queue lock */
extern s32 *sndIopHeader; /* configuration block the IOP driver wrote */
extern void *sndIopStatusAddr; /* status block in IOP memory */
extern s32 sndIopCmdAddr; /* command buffer in IOP memory */
extern s16 sndIopCmdBatchSeq; /* sequence number of the batch */
extern IopCommand *sndIopCmdBufPtr; /* the queue */
extern u8 sndIopStatusRecvData[0x40];
extern SifDmaTransfer sndIopCmdDmaDesc;

extern FsHandle sndStrmSlots[];
extern u8 sndFsSectorBuf[0x800];
extern u8 *sndFsDirBuf; /* scratch memory for reading directories */
extern s32 sndStrmFetchSlot; /* handle whose transfer is under way, or negative */
extern s32 sndFsRootDirLsn;
extern s32 sndFsRootDirSize;
extern FsEntry *sndFsRootDir; /* current directory */
extern FsEntry *sndFsCurDir;
extern char sndFsNameBuf[];

extern s32 strcmp(const char *a, const char *b);
extern s32 fsOpen(char *path);
extern s32 fsSeek(s32 handle, s32 sector);
extern s32 fsRead(s32 handle, s32 sectors);
extern s32 fsAvailable(s32 handle, void *info);
extern s32 fsTransfer(s32 handle, u8 *destination, s32 sectors);
extern s32 fsClose(s32 handle);
extern s32 fsReadSectors(void *destination, s32 lba, s32 sectors);
extern s32 fsReadTree(s32 lba, s32 size, FsEntry *out);
extern s32 sndFsRootDirLsn; /* the root directory: sector */
extern s32 sndFsRootDirSize; /* and size */

s32 fsReadPart(char *path, u8 *destination, s32 first, s32 sectors);
s32 fsFind(char *path, FsInfo *info);

s32 iopGetStatus58(void) {
    return (s32)sndIopStatus + 0x58;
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
    if (sndIopCmdDmaBusy != 0 && SifDmaStat(sndIopCmdDmaId) >= 0) {
        return 0;
    }
    return 1;
}

s32 iopCommand(s16 command, s32 a, s32 b, s32 c) {
    IopCommand *queue;
    s32 count;

    if (sndIopCmdLock != 0) {
        return 0;
    }
    if (sndIopCmdCount >= 23) {
        return 0;
    }
    sndIopCmdLock = 1;
    queue = sndIopCmdBufPtr;
    count = sndIopCmdCount;
    queue[count].sequence = sndIopCmdSeq;
    queue[count].command = command;
    queue[count].a = a;
    queue[count].b = b;
    queue[count].c = c;
    count++;
    queue[count].command = 0;
    sndIopCmdCount = count;
    if (++sndIopCmdSeq == 0) {
        sndIopCmdSeq = 1;
    }
    sndIopCmdLock = 0;
    return 1;
}

s32 iopSendCommands(void) {
    if (sndIopCmdDmaBusy == 1 && sndIopStatus->acknowledged != sndIopCmdBatchSeq) {
        return 0;
    }
    if (sndIopCmdCount <= 0) {
        return 0;
    }
    FlushCache(0);
    sndIopCmdDmaDesc.source = (u32)sndIopCmdBufPtr;
    sndIopCmdDmaDesc.destination = sndIopCmdAddr;
    sndIopCmdDmaDesc.size = 0x200;
    sndIopCmdDmaBusy = 0;
    sndIopCmdDmaDesc.mode = 0;
    if ((sndIopCmdDmaId = SifSetDma(&sndIopCmdDmaDesc, 1)) != 0) {
        sndIopCmdCount = 0;
        sndIopCmdBatchSeq = sndIopCmdBufPtr->sequence;
        sndIopCmdDmaBusy = 1;
        sndIopStringCmdPending = 0;
        return 1;
    }
    return 0;
}

s32 iopStatusReady(void) {
    if (sndIopStatusRecvBusy != 0 && sceSifCheckStatRpc(sndIopStatusRecvData) != 0) {
        return 0;
    }
    return 1;
}

s32 iopFetchStatus(void) {
    s32 result;

    result = sceSifGetOtherData(sndIopStatusRecvData, sndIopStatusAddr, (void *)0x107100, sndIopHeader[2], 1);
    if (result == 0) {
        sndIopStatusRecvBusy = 1;
    } else {
        sndIopStatusRecvBusy = 0;
    }
    return result;
}

void iopDelay(void) {
    s32 i;

    for (i = 0x120000; --i != 0;) {
    }
}

s32 fsInit(FsEntry *tree, u8 *scratch) {
    s32 result;
    u8 *pvd;

    result = iopCommand(0x100, 0, 0, 0);
    iopUpdate();
    iopDelay();
    while (fsReadSectors(sndFsSectorBuf, 16, 1) < 0) {
    }
    sndFsDirBuf = scratch;
    pvd = sndFsSectorBuf;
    sndFsRootDirLsn = (pvd[0xA2] << 24) + (pvd[0xA3] << 16) + (pvd[0xA4] << 8) + pvd[0xA5];
    sndFsRootDirSize = (pvd[0xAA] << 24) + (pvd[0xAB] << 16) + (pvd[0xAC] << 8) + pvd[0xAD];
    while (fsReadTree(sndFsRootDirLsn, sndFsRootDirSize, tree) < 0) {
        iopUpdate();
        iopDelay();
    }
    sndFsRootDir = tree;
    sndFsCurDir = tree;
    return result;
}
