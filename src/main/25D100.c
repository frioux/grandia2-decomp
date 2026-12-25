#include "common.h"

extern s32 D_002E7500;
extern s32 D_002E74FC;

void func_0025D100(u32 arg0) {
    D_002E7500 = ((arg0 >> 1) & 0xFF000000) | (arg0 & 0xFFFFFF);
}

void func_0025D128(s32 arg0, u32 arg1) {
    D_002E74FC = arg0;
    D_002E7500 = ((arg1 >> 1) & 0xFF000000) | (arg1 & 0xFFFFFF);
}
