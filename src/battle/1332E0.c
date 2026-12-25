#include "common.h"

extern s32 D_00165DDC;
extern s32 D_00165DD0;

void func_001332E0(s32 arg0) {
    if (arg0 == 0) {
        D_00165DDC = 0;
        return;
    }
    D_00165DDC = 1;
}

void func_00133300(s32 arg0) {
    *(f32 *)((u8 *)(&D_00165DD0) + 0) = 1.0f;
    *(s32 *)((u8 *)(&D_00165DD0) + 4) = arg0;
}
