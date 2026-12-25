/* permuter best, score 120 (it may carry permuter constructs). Earlier note:
 G: 8 
*/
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

s32 fsFind(char *path, FsInfo *info) {
    FsEntry *entry;
    char *name;
    s32 i;
    s32 last;
    s32 size;
    char *p;
    if (info == 0) {
        if (entry) {
            return -0xC;
        } else {
            return -0xC;
        }
    }
    if (path != 0) {
        entry = D_004017FC;
        p = path;
        for (;;) {
            i = 0;
            name = D_00DBD5A8;
            *name = *(p++);
            if ((*name) != 0) {
                last = 0;
                do {
                    if (((*name) == '/') || ((*name) == '\\')) {
                        *name = 0;
                        last = 1;
                        break;
                    }
                    if ((++i) == 16) {
                        goto fail;
                    }
                    name++;
                    *name = *(p++);
                }
                while ((*name) != 0);
            }
            while ((entry->lba > 0) && (strcmp(entry->name, D_00DBD5A8) != 0)) {
                entry++;
                if (entry->lba == (-1)) {
                    return -1;
                }
            }
            if ((entry->type != 2) && (!last)) {
                break;
            }
            entry = entry->children;
        }
        info->lba = entry->lba;
        size = entry->size;
        info->size = size;
        return size;
    }
    fail:
    return -1;
}
