#include "common.h"
/* G: 8 */

typedef struct  {
    s16 sequence;
    s16 command;
    s32 a;
    s32 b;
    s32 c;
} IopCommand;
typedef struct  {
    s16 busy;
    s16 unk2;
    u32 lba;
    s32 size;
    s32 position;
} FsHandle;
typedef struct  {
    s16 state;
    s16 ready;
    s16 readAt;
    s16 writeAt;
    s16 capacity;
    u8 padA[6];
    u8 *buffer;
    u8 pad14[0xC];
} IopFile;
typedef struct  {
    u8 pad0[0xC];
    s16 acknowledged;
    s16 count;
    u32 discState;
    u8 pad14[8];
    s16 discError;
    u8 pad1E[2];
    u32 discType;
    u8 pad24[4];
    u32 unk28;
    u8 pad2C[0x54];
    IopFile files[4];
} IopStatus;
typedef struct  {
    u32 type;
    u32 state;
    s32 error;
    s32 zero;
    u32 unk;
} DiscStatus;
typedef struct FsEntry {
    char name[0xE];
    s16 type;
    s32 lba;
    s32 size;
    struct FsEntry *children;
    u32 unk1C;
} FsEntry;
typedef struct  {
    u32 lba;
    s32 size;
} FsInfo;
typedef struct  {
    u32 source;
    u32 destination;
    s32 size;
    s32 mode;
} SifDmaTransfer;
typedef struct  {
    s32 ready;
    s32 unk4;
    u8 *buffer;
    s32 writeAt;
    s32 capacity;
} FsBuffer;
extern void iopUpdate(void);
extern s32 sceSifLoadModule(const char *path, s32 args, void *argp);
extern s32 SifDmaStat(s32 id);
extern s32 SifSetDma(SifDmaTransfer *transfer, s32 count);
extern void FlushCache(s32 mode);
extern s32 sceSifCheckStatRpc(void *client);
extern s32 sceSifGetOtherData(void *receive, void *source, void *destination, s32 size, s32 mode);
extern IopStatus *sndIopStatus;
extern s8 sndIopStatusRecvBusy;
extern s8 sndIopCmdDmaBusy;
extern s8 sndIopStringCmdPending;
extern s16 sndIopCmdSeq;
extern s16 sndIopCmdDmaId;
extern s32 sndIopCmdCount;
extern s8 sndIopCmdLock;
extern s32 *sndIopHeader;
extern void *sndIopStatusAddr;
extern s32 sndIopCmdAddr;
extern s16 sndIopCmdBatchSeq;
extern IopCommand *sndIopCmdBufPtr;
extern u8 sndIopStatusRecvData[0x40];
extern SifDmaTransfer sndIopCmdDmaDesc;
extern FsHandle sndStrmSlots[];
extern u8 sndFsSectorBuf[0x800];
extern u8 *sndFsDirBuf;
extern s32 sndStrmFetchSlot;
extern s32 sndFsRootDirLsn;
extern s32 sndFsRootDirSize;
extern FsEntry *sndFsRootDir;
extern FsEntry *sndFsCurDir;
extern char sndFsNameBuf[];
extern s32 strcmp(const char *a, const char *b);
extern s32 fsOpen(char *path);
extern s32 fsSeek(s32 handle, s32 sector);
extern s32 fsRead(s32 handle, s32 sectors);
extern s32 fsAvailable(u32 handle, FsBuffer *info);
extern s32 fsTransfer(s32 handle, u8 *destination, s32 sectors);
extern s32 fsClose(s32 handle);
extern s32 fsReadSectors(void *destination, s32 lba, s32 sectors);
extern s32 fsReadTree(s32 lba, s32 size, FsEntry *out);

s32 fsReadPart(char *path, u8 *destination, s32 first, s32 sectors);
s32 fsFind(char *path, FsInfo *info);
extern s16 sndIopWaitSeq;
extern s16 sndStrmUploadSeq;
extern s16 sndStrmUploadDmaId;
extern s32 sndStrmUploadSlot;
extern s32 sndStrmUploadCount;
extern s32 sndStrmUploadRemain;
extern s32 sndStrmUploadLastOfs;
extern s32 D_004017D8;
extern u8 *sndStrmUploadSrc2;
extern s32 D_004017F8;
extern SifDmaTransfer sndStrmUploadDmaDesc;
extern s32 fsStartTransfer(u32 handle, u8 *destination, s32 sectors);
extern s32 fsPumpTransfer(u32 handle);
extern s32 fsPumpWrite(void);
extern void fsParseRecord(u8 *record, FsEntry *entry);

s32 fsAvailable(u32 handle, FsBuffer *info) {
    IopStatus *iop;
    s32 ready;
    s32 elapsed;
    if (handle >= 4) {
        return -2;
    }
    iop = sndIopStatus;
    ready = iop->files[handle].ready;
    if (sndIopWaitSeq != 0) {
        elapsed = iop->count - sndIopWaitSeq;
        if (elapsed < (-0x7FFF)) {
            elapsed += 0x10000;
        }
        if (((u32) elapsed) > 0x7FFF) {
            ready = 0;
        }
    }
    if (info != 0) {
        info->ready = ready;
        info->unk4 = 0;
        info->buffer = sndIopStatus->files[handle].buffer;
        info->writeAt = iop->files[handle].writeAt;
        info->capacity = iop->files[handle].capacity;
    }
    return ready;
}
