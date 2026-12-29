/* score 445: the disc computes sector + 0x800 and size - 1 into their own
 * registers in both arms, and copies the first; ours adds in place in the
 * second arm, which also swaps the saved registers of three locals. */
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
extern void iopUpdate(void);
extern s32 sceSifLoadModule(const char *path, s32 args, void *argp);
extern s32 SifDmaStat(s32 id);
extern s32 SifSetDma(SifDmaTransfer *transfer, s32 count);
extern void FlushCache(s32 mode);
extern s32 sceSifCheckStatRpc(void *client);
extern s32 sceSifGetOtherData(void *receive, void *source, void *destination, s32 size, s32 mode);
extern IopStatus *sndIopStatus;
extern volatile s8 sndIopStatusRecvBusy;
extern volatile s8 sndIopCmdDmaBusy;
extern volatile s8 sndIopStringCmdPending;
extern volatile s16 sndIopCmdSeq;
extern volatile s16 sndIopCmdDmaId;
extern volatile s32 sndIopCmdCount;
extern volatile s8 sndIopCmdLock;
extern s32 *sndIopHeader;
extern void *sndIopStatusAddr;
extern volatile s32 sndIopCmdAddr;
extern volatile s16 sndIopCmdBatchSeq;
extern IopCommand *sndIopCmdBufPtr;
extern volatile u8 sndIopStatusRecvData[0x40];
extern SifDmaTransfer sndIopCmdDmaDesc;
extern FsHandle sndStrmSlots[];
extern volatile u8 sndFsSectorBuf[0x800];
extern u8 *sndFsDirBuf;
extern volatile s32 sndStrmFetchSlot;
extern volatile s32 sndFsRootDirLsn;
extern volatile s32 sndFsRootDirSize;
extern FsEntry *sndFsRootDir;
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
typedef struct  {
    s32 ready;
    s32 unk4;
    u8 *buffer;
    s32 writeAt;
    s32 capacity;
} FsBuffer;
extern volatile s16 sndIopWaitSeq;
extern volatile s16 sndStrmUploadSeq;
extern volatile s16 sndStrmUploadDmaId;
extern volatile s32 sndStrmUploadSlot;
extern volatile s32 sndStrmUploadCount;
extern volatile s32 sndStrmUploadRemain;
extern volatile s32 sndStrmUploadLastOfs;
extern s32 D_004017D8;
extern u8 *sndStrmUploadSrc2;
extern volatile s32 D_004017F8;
extern SifDmaTransfer sndStrmUploadDmaDesc;
extern s32 fsStartTransfer(u32 handle, u8 *destination, s32 sectors);
extern s32 fsPumpTransfer(u32 handle);
extern s32 fsPumpWrite(void);
extern void fsParseRecord();
s32 fsReadTree(s32 lba, s32 size, FsEntry *out) {
    s8 *sector;
    s8 *record;
    FsEntry *entry;
    FsEntry *free;
    FsEntry *p;
    s32 count;
    s32 length;
    sector = (void *) ((((u32) sndFsDirBuf + D_004017D8 + 0x7F) & 0x7FFFF80) | 0x20000000);
    D_004017D8 += 0x100 + size;
    size = (size >> 11) + ((size & 0x7FF) != 0);
    count = 0;
    p = out;
    entry = p;
    while (fsReadSectors(sector, lba, size) < 0) {
    }
    while (size > 0) {
        record = sector;
        if (*record > 0) {
            do {
                length = *record;
                if (length <= 0) {
                    break;
                }
                fsParseRecord(record, entry);
                if (count == 0) {
                    entry->name[0] = '.';
                    entry->name[1] = 0;
                }
                if (count == 1) {
                    entry->name[1] = '.';
                    entry->name[0] = '.';
                    entry->name[2] = 0;
                }
                entry++;
                record += length;
                entry->name[0] = 0;
                count++;
                D_004017F8++;
            } while (*record > 0);
            size--;
            sector += 0x800;
        } else {
            size--;
            sector += 0x800;
        }
    }
    free = entry + 1;
    entry->lba = -1;
    for (; p->name[0] != 0; p++) {
        if (p->type == 2 && p->name[0] != '.') {
            p->children = free;
            length = fsReadTree(p->lba, p->size, free);
            free += length;
            count += length + 1;
            free->name[0] = 0;
            free->lba = -1;
            free++;
        }
    }
    return count;
}
