#include "common.h"

extern f32 D_002E7138[3];
extern s32 D_002E7578[];

void func_0025E030(f32 x, f32 y, f32 z) {
    D_002E7138[0] = z;
    D_002E7138[1] = y;
    D_002E7138[2] = x;
}

void func_0025E048(s32 i, s32 value) {
    s32 j;

    if (i == 0) {
        for (j = 3; j >= 0; j--) {
            D_002E7578[j] = value;
        }
    } else {
        D_002E7578[i - 1] = value;
    }
}
