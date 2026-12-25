#include "common.h"

typedef struct {
    s32 unk0;
    f32 v1[3];
    f32 v2[3];
    s32 pad1C[3];
    f32 unk28;
    f32 unk2C;
} Light;

extern Light D_002E73A8[];

void func_002577A8(s32 i, f32 x, f32 y) {
    s32 j;

    if (i == 0) {
        for (j = 2; j < 7; j++) {
            D_002E73A8[j].unk28 = x;
            D_002E73A8[j].unk2C = y;
        }
    } else {
        D_002E73A8[i].unk28 = x;
        D_002E73A8[i].unk2C = y;
    }
}
