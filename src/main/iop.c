/* The link to the IOP driver: loading it, the command queue and the status it
 * sends back. */
/* G: 8 */
#include "common.h"
#include "fs.h"

typedef struct {
    u8 unk0[0x24];
    void *serve;
} SifRpcClient;

extern void sceSifInitRpc(s32);
extern s32 printf(const char *, ...);
extern s32 sceCdInit(s32);
extern s32 sceCdMmode(s32);
extern s32 sceSifRebootIop(const char *);
extern s32 sceSifSyncIop(void);
extern void sceSifInitIopHeap(void);
extern void sceSifLoadFileReset(void);
extern void sceFsReset(void);
extern void SifSetDChain(void);
extern u8 sndIopCmdBuf[];
extern u8 sndPcmBuf[0x8000];
extern IopCommand *sndIopCmdBufPtr;
/* sequence number of the batch */
extern u32 *sndIopHeader;
/* queue lock */
extern IopStatus *sndIopStatus;
extern s32 sndIopStatusAddr;
/* configuration block the IOP driver wrote */
extern s32 sndIopCmdAddr;
extern s32 sndIopHeaderWord14;
extern SifRpcClient sysIopRpcClient;
extern u8 sysIopRpcSendData[0x20];
extern u8 sysIopRpcRecvBuf[0x20];
extern s32 sceSifBindRpc(SifRpcClient *client, s32 id, s32 mode);
extern s32 sceSifCallRpc(SifRpcClient *client, s32 function, s32 mode, void *send, s32 send_size,
                         void *receive, s32 receive_size, void *end_function, void *end_argument);
extern s16 sndIopWaitSeq;
/* the command queue */
extern s8 sndIopStringCmdPending;
extern s32 sceSifLoadModule(const char *path, s32 args, void *argp);
extern s32 SifDmaStat(s32 id);
extern s32 SifSetDma(sceSifDmaData *transfer, s32 count);
extern void FlushCache(s32 mode);
extern s32 sceSifCheckStatRpc(void *client);
extern s32 sceSifGetOtherData(void *receive, void *source, void *destination, s32 size, s32 mode);
extern s8 sndIopStatusRecvBusy;
/* a status fetch is in flight */
extern s8 sndIopCmdDmaBusy;
/* the queued batch holds a file name */
extern s16 sndIopCmdSeq;
/* next sequence number */
extern s16 sndIopCmdDmaId;
/* DMA id of the batch */
extern s32 sndIopCmdCount;
/* commands queued */
extern s8 sndIopCmdLock;
/* command buffer in IOP memory */
extern s16 sndIopCmdBatchSeq;
/* the queue */
extern u8 sndIopStatusRecvData[0x40];
extern sceSifDmaData sndIopCmdDmaDesc;
extern FsHandle sndStrmSlots[];
extern u8 sndFsSectorBuf[0x800];
extern u8 *sndFsDirBuf;
/* scratch memory for reading directories */
extern s32 sndStrmFetchSlot;
/* handle whose transfer is under way, or negative */
extern s32 sndFsRootDirLsn;
extern s32 sndFsRootDirSize;
extern FsEntry *sndFsRootDir;
/* current directory */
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
/* and size */
s32 fsReadPart(char *path, u8 *destination, s32 first, s32 sectors);
s32 fsFind(char *path, FsInfo *info);

void iopLoadModule(const char *path);
void iopDelay(void);
s32 iopBindDriver(void);
s32 iopDmaDone(void);
s32 iopSendCommands(void);
s32 iopStatusReady(void);
s32 iopFetchStatus(void);
s32 iopCommand(s16 command, s32 a, s32 b, s32 c);

/* Restart the I/O processor with the sound driver's modules and fetch its addresses. */
void sdInit(void) {
    s32 i;

    sceSifInitRpc(0);
    printf(STR_003FE7E0, 2);
    sceCdInit(0);
    sceCdMmode(2);
    while (sceSifRebootIop(STR_003FE7F8) == 0) {
    }
    while (sceSifSyncIop() == 0) {
    }
    sceSifInitRpc(0);
    sceSifInitIopHeap();
    sceSifLoadFileReset();
    sceCdInit(0);
    sceCdMmode(2);
    sceFsReset();
    iopLoadModule(STR_003FE818);
    iopLoadModule(STR_003FE838);
    iopLoadModule(STR_003FE858);
    iopLoadModule(STR_003FE878);
    iopLoadModule(STR_003FE898);
    iopLoadModule(STR_003FE8B8);
    for (i = 0x1F3; i >= 0; i--) {
    }
    sceSifInitRpc(0);
    iopDelay();
    iopBindDriver();
    for (i = 0x1F3; i >= 0; i--) {
    }
    sndIopCmdBufPtr = (IopCommand *)sndIopCmdBuf;
    for (i = 0; i < 0x8000; i++) {
        sndPcmBuf[i] = 0;
    }
    sndIopHeader = (u32 *) 0x20107000;
    do {
        for (i = 0x1F3; i >= 0; i--) {
        }
    } while (*(volatile u32 *) 0x20107000 != 0x5A5AA5A5);
    for (i = 0x1F3; i >= 0; i--) {
    }
    {
        s32 *answer = (s32 *) sndIopHeader;

        sndIopStatusAddr = answer[1];
        sndIopCmdAddr = answer[3];
        sndIopHeaderWord14 = answer[5];
    }
    sndIopStatus = (IopStatus *)0x20107100;
    SifSetDChain();
}

/* binds to the sound driver's RPC server and hands it the two buffers */
s32 iopBindDriver(void) {
    s32 i;

    do {
        if (sceSifBindRpc(&sysIopRpcClient, 0x415249, 0) < 0) {
            for (;;) {
            }
        }
        i = 10000;
        do {
        } while (--i != -1);
    } while (sysIopRpcClient.serve == 0);
    i = 10000;
    do {
    } while (--i != -1);
    sceSifCallRpc(&sysIopRpcClient, 0, 3, sysIopRpcSendData, 0x20, sysIopRpcRecvBuf, 0x20, 0, 0);
    return 1;
}

void iopEmptyStub(void) {
}

/* sends what is queued and asks for the IOP's status; called every frame and
   from every wait loop */
void iopUpdate(void) {
    s32 elapsed;

    elapsed = sndIopStatus->count - sndIopWaitSeq;
    if (iopDmaDone() != 0) {
        iopSendCommands();
    }
    if (iopStatusReady() != 0) {
        iopFetchStatus();
    }
    elapsed &= 0xFFFF;
    if (elapsed < 0x2000) {
        sndIopWaitSeq = 0;
    }
}

/* command 0x80: a file name, which travels after the commands themselves */
s32 iopSendName(char *name) {
    u8 *d;
    s32 length = 0;

    d = (u8 *)sndIopCmdBufPtr + 0x180;
    if (sndIopStringCmdPending != 0) {
        return -1;
    }
    /* entering the loop at its test is what matches */
    goto test;
    do {
        *d++ = *name++;
        if (++length >= 0x7F) {
            break;
        }
    test:;
    } while (*name != 0);
    *d = 0;
    if (iopCommand(0x80, 0x180, d, length) == 0) {
        return -2;
    }
    sndIopStringCmdPending = 1;
    return 0;
}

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
    queue = (void *)sndIopCmdBufPtr;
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
    sndIopCmdDmaDesc.data = (u32)sndIopCmdBufPtr;
    sndIopCmdDmaDesc.addr = sndIopCmdAddr;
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

    result = sceSifGetOtherData(sndIopStatusRecvData, (void *)sndIopStatusAddr, (void *)0x107100, sndIopHeader[2], 1);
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
