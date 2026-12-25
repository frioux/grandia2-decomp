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

extern s32 D_00183184;
void func_0017B148(s32, s32, s32, s32);
void func_00179D18(Rect179D18 *);

void func_00179BE0(Rect179D18 *r) {
    s32 w = r->w;
    s32 h = r->h;
    s32 i;
    s32 j;

    for (i = 0; i < h; i++) {
        for (j = 0; j < w; j++) {
            func_0017B148(r->x + j, r->y + i, 0x200, 6);
        }
    }
    r->w = 0x200;
    r->h = 0x80;
    r->x = 0;
    r->y = 0;
    D_00183184 = 1;
    for (i = 0; i < h; i++) {
        for (j = 0; j < 0x20; j++) {
            func_0017B148(j, i, 0x20, 6);
        }
    }
    D_00183184 = 0;
    func_00179D18(r);
}
