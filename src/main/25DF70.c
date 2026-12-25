#include "common.h"

extern f32 D_002E7538[];
extern f32 D_002E7548[];
extern s32 D_002E7558[];

void func_0025DF70(s32 index, f32 a, f32 b) {
    D_002E7538[index - 2] = a;
    D_002E7548[index - 2] = b;
}

void func_0025DFA0(s32 i, s32 value) {
    s32 j;

    if (i == 0) {
        for (j = 3; j >= 0; j--) {
            D_002E7558[j] = value;
        }
    } else {
        D_002E7558[i - 1] = value;
    }
}
