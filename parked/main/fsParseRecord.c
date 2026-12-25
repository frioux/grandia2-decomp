/* levers best, score 1560. */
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
extern s8 D_00401780;
extern s8 D_00401782;
extern s8 D_00401783;
extern s16 D_00401784;
extern s16 D_00401786;
extern s32 D_00401788;
extern s8 D_00401798;
extern s32 *D_0040179C;
extern void *D_004017A4;
extern s32 D_004017A8;
extern s16 D_004017B0;
extern IopCommand *D_004017B4;
extern u8 D_00DBD080[0x40];
extern SifDmaTransfer D_00DBD0C0;
extern FsHandle D_003F2BD0[];
extern u8 D_003F2C80[0x800];
extern u8 *D_00401A00;
extern s32 D_004017BC;
extern s32 D_004017EC;
extern s32 D_004017F0;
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
extern s16 D_004017C0;
extern s16 D_004017C2;
extern s16 D_004017C4;
extern s32 D_004017C8;
extern s32 D_004017CC;
extern s32 D_004017D0;
extern s32 D_004017D4;
extern s32 D_004017D8;
extern u8 *D_004017E0;
extern s32 D_004017F8;
extern SifDmaTransfer D_003F2BA0;
extern s32 fsStartTransfer(u32 handle, u8 *destination, s32 sectors);
extern s32 fsPumpTransfer(u32 handle);
extern s32 fsPumpWrite(void);
extern void fsParseRecord(u8 *record, FsEntry *entry);

void fsParseRecord(u8 *record, FsEntry *entry) {
    s32 i;
    s32 c;
    s32 temp_new;
    for (i = 13; i >= 0; i--) {
        entry->name[i] = 0;
    }
    i = 0;
    if (((s8) record[0x20]) > 0) {
        c = record[0x21];
        if (((s8) c) != 0) {
            entry->name[0] = c;
            if (((s8) c) == ';') {
                entry->name[0] = 0;
            } else {
                while ((++i) < ((s8) record[0x20])) {
                    c = record[0x21 + i];
                    entry->name[i] = c;
                    if (((s8) c) == ';') {
                        entry->name[i] = 0;
                        break;
                    }
                    if (((s8) c) == 0) {
                        break;
                    }
                }
            }
        }
    }
    temp_new = ((((s8) record[6]) << 24) + (record[7] << 16)) + (record[8] << 8);
    entry->lba = temp_new + record[9];
    entry->size = (((((s8) record[0xE]) << 24) + (record[0xF] << 0x8)) + (record[0x10] << 8)) + record[0x11];
    entry->type = (s8) record[0x19];
    entry->unk1C = 0;
    entry->children = 0;
}
