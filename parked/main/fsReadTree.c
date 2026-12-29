/* levers best, score 2070. */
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
extern IopStatus *D_004017A0;
extern volatile s8 D_00401780;
extern volatile s8 D_00401782;
extern volatile s8 D_00401783;
extern volatile s16 D_00401784;
extern volatile s16 D_00401786;
extern volatile s32 D_00401788;
extern volatile s8 D_00401798;
extern s32 *D_0040179C;
extern void *D_004017A4;
extern volatile s32 D_004017A8;
extern volatile s16 D_004017B0;
extern IopCommand *D_004017B4;
extern volatile u8 D_00DBD080[0x40];
extern SifDmaTransfer D_00DBD0C0;
extern FsHandle D_003F2BD0[];
extern volatile u8 D_003F2C80[0x800];
extern u8 *D_00401A00;
extern volatile s32 D_004017BC;
extern volatile s32 D_004017EC;
extern volatile s32 D_004017F0;
extern FsEntry *D_004017FC;
extern FsEntry *D_00401800;
extern char D_00DBD5A8[];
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
extern volatile s16 D_004017C0;
extern volatile s16 D_004017C2;
extern volatile s16 D_004017C4;
extern volatile s32 D_004017C8;
extern volatile s32 D_004017CC;
extern volatile s32 D_004017D0;
extern volatile s32 D_004017D4;
extern volatile s32 D_004017D8;
extern u8 *D_004017E0;
extern volatile s32 D_004017F8;
extern SifDmaTransfer D_003F2BA0;
extern s32 fsStartTransfer(u32 handle, u8 *destination, s32 sectors);
extern s32 fsPumpTransfer(u32 handle);
extern s32 fsPumpWrite(void);
extern void fsParseRecord();

s32 fsReadTree(s32 lba, s32 size, FsEntry *out) {
    u8 *buffer;
    u8 *sector;
    u8 *record;
    FsEntry *entry;
    FsEntry *free;
    s32 sectors;
    s32 count;
    s32 length;
    s32 children;
    buffer = (u8 *) ((((((u32) D_00401A00) + D_004017D8) + 0x7F) & 0x7FFFF80) | 0x20000000);
    sector = buffer;
    D_004017D8 = size + (D_004017D8 + 0x100);
    sectors = (size >> 11) + ((size & 0x7FF) != 0);
    count = 0;
    entry = out;
    while (fsReadSectors(buffer, lba, sectors) < 0) {
    }
    while (sectors > 0) {
        record = sector;
        if (((s8) (*sector)) > 0) {
            sectors--;
            while ((length = (s16) (*record)) > 0) {
                fsParseRecord(record, entry, size, size, size);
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
            }
            do {
            }
            while (0);
            sector += 0x800;
        } else {
            sectors--;
            sector += 0x800;
        }
    }
    free = entry + 1;
    entry->lba = -1;
    for (entry = out; entry->name[0] != 0; entry++) {
        if ((entry->type == 2) && (entry->name[0] != '.')) {
            entry->children = free;
            children = fsReadTree(entry->lba, entry->size, free);
            free += children;
            count += children + 1;
            free->name[0] = 0;
            free->lba = -1;
            free++;
        }
    }
    return count;
}
