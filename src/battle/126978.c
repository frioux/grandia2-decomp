#include "common.h"

typedef struct  {
    s32 mode;
    s32 unk4;
    s32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
} Unk165C88;
extern Unk165C88 D_00165C88;

void func_00126978(s32 a, s32 b, f32 x, f32 y, f32 z, f32 w) {
    if (((a == 0) && (y == 0.0f)) && (w == 0.0f)) {
        D_00165C88.mode = 0;
        D_00165C88.unk1C = (D_00165C88.unk20 = 0.0f);
        return;
    }
    if (b == 0) {
        D_00165C88.mode = 1;
    } else {
        D_00165C88.mode = 2;
    }
    D_00165C88.unk8 = a;
    D_00165C88.unk4 = a;
    D_00165C88.unkC = x;
    D_00165C88.unk10 = y;
    D_00165C88.unk14 = z;
    D_00165C88.unk18 = w;
    D_00165C88.unk24 = (D_00165C88.unk28 = 0.0f);
}
