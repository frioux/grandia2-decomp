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

s32 fsReadPart(char *path, u8 *destination, s32 first, s32 sectors);
s32 fsFind(char *path, FsInfo *info);

s32 fsDiscStatus(DiscStatus *status) {
    IopStatus *iop;

    iop = sndIopStatus;
    if (status != 0) {
        status->state = iop->discState;
        status->error = iop->discError;
        status->zero = 0;
        status->unk = iop->unk28;
        status->type = iop->discType;
    }
    return iop->discType;
}
