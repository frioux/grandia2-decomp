#include "common.h"

typedef struct  {
    s8 used;
    u8 unk1;
    u8 pad2[10];
    s32 index;
    s32 sectors;
    s32 size;
    s32 pos;
    u8 pad1C[0xC];
    s32 handle;
    u8 pad2C[4];
} H;
typedef struct  {
    s32 offset;
    s32 size;
} Item;
typedef struct  {
    s32 unk0;
    s32 count;
    Item items[1];
} Arc;
typedef struct  {
    u8 pad0[0x18];
    char name[0x20];
    s32 handle;
    u8 dir[0x3C];
    Arc *arc;
} File;
extern H gAfsHandles[];
extern File gAfsPartitions[];
extern s32 gdFsOpen(char *, u8 *);
extern void gdFsClose(s32);
extern s32 gdFsSeek();

H *afsOpen(s32 n, s32 item) {
    H *h;
    s32 i;
    if ((gAfsPartitions[n].arc != 0) && (item < gAfsPartitions[n].arc->count)) {
        s32 f = gdFsOpen(gAfsPartitions[n].name, gAfsPartitions[n].dir);
        gAfsPartitions[n].handle = f;
        if (f != 0) {
            if (gdFsSeek(f, (gAfsPartitions[n].arc->items[item].offset + 0x7FF) >> 11, 0) != 0) {
                gdFsClose(gAfsPartitions[n].handle);
                return 0;
            }
            for (i = 0, h = gAfsHandles; i < 0x10; i++, h++) {
                if (!h->used) {
                    break;
                }
            }
            if (i >= 0x10) {
                for (;;) {
                }
            }
            h->used = 1;
            h->unk1 = 0;
            h->size = gAfsPartitions[n].arc->items[item].size;
            h->index = n;
            h->handle = gAfsPartitions[n].handle;
            h->sectors = (h->size + 0x7FF) >> 11;
            h->pos = 0;
            return h;
        }
    }
    return 0;
}
