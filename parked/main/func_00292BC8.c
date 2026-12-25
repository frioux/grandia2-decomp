/* 195: the order the last fields are stored in. */
#include "common.h"

typedef struct {
    s32 type;
    s32 used;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 unk18;
    s32 unk1C;
    s32 flags;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30[4];
} E;
extern E D_01142090[];
extern void func_00292A78(s32 *, s32 *, E *);

E *func_00292BC8(s32 a, s32 x, s32 y, s32 w, s32 h, s32 f, s32 g, s32 k) {
    s32 i;

    for (i = 0x7F; i >= 0 && D_01142090[i].used != 0; i--) {
    }

    D_01142090[i].x = x;
    D_01142090[i].y = y;
    D_01142090[i].w = w;
    D_01142090[i].h = h;
    D_01142090[i].flags = 0;
    D_01142090[i].unk24 = 0;
    D_01142090[i].unk28 = 1;
    D_01142090[i].unk18 = f;
    D_01142090[i].type = 0;
    D_01142090[i].used = a;
    D_01142090[i].unk1C = g;
    D_01142090[i].unk2C = k;
    func_00292A78(&D_01142090[i].w, &D_01142090[i].h, &D_01142090[i]);
    return &D_01142090[i];
}
