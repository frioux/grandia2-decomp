#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 w;
    s32 h;
    s32 x;
    s32 y;
    s32 unk18;
} Rect179D18;

extern s32 D_0018EFA0;
void func_0017FD30(s32, s32, s32, s32);
void func_0017E8A0(Rect179D18 *);

void func_0017E768(Rect179D18 *r) {
    s32 w = r->w;
    s32 h = r->h;
    s32 i;
    s32 j;

    for (i = 0; i < h; i++) {
        for (j = 0; j < w; j++) {
            func_0017FD30(r->x + j, r->y + i, 0x200, 6);
        }
    }
    r->w = 0x200;
    r->h = 0x80;
    r->x = 0;
    r->y = 0;
    D_0018EFA0 = 1;
    for (i = 0; i < h; i++) {
        for (j = 0; j < 0x20; j++) {
            func_0017FD30(j, i, 0x20, 6);
        }
    }
    D_0018EFA0 = 0;
    func_0017E8A0(r);
}
