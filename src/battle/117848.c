#include "common.h"
#include "battle.h"

extern s32 D_0016CC10[];

void func_00117848(s32 a, s32 b, s32 c, s32 d) {
    D_0016CC10[0] = a;
    D_0016CC10[4] = c;
    D_0016CC10[2] = d;
    D_0016CC10[3] = b;
    D_0016CC10[1] = 0;
}

void func_00117868(void) {
    if (D_0016CC10[1] < D_0016CC10[2]) {
        D_0016CC10[1]++;
    }
}
