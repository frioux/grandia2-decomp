/* levers best, score 250. */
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
extern H D_00401B20[];
extern File D_00401E20[];
extern s32 func_00255330(char *, u8 *);
extern void func_00254D90(s32);
extern s32 func_00255768();

H *func_00252480(s32 n, s32 item) {
    H *h;
    s32 i;
    if ((D_00401E20[n].arc != 0) && (item < D_00401E20[n].arc->count)) {
        s32 f = func_00255330(D_00401E20[n].name, D_00401E20[n].dir);
        if (f != 0) {
            D_00401E20[n].handle = f;
            do {
            }
            while (0);
            if (func_00255768(f, (D_00401E20[n].arc->items[item].offset + 0x7FF) >> 11) != 0) {
                func_00254D90(D_00401E20[n].handle);
                return 0;
            }
            h = D_00401B20;
            for (i = 0; i < 0x10; i++, h++) {
                if (h->used == 0) {
                    break;
                }
            }
            if (i >= 0x10) {
                for (;;) {
                }
            }
            h->used = 1;
            h->unk1 = 0;
            h->size = D_00401E20[n].arc->items[item].size;
            h->index = n;
            h->handle = D_00401E20[n].handle;
            h->sectors = (h->size + 0x7FF) >> 11;
            h->pos = 0;
            return h;
        }
    }
    return 0;
}
