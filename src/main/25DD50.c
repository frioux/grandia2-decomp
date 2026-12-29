#include "common.h"

extern s32 D_002E7650;
extern u32 D_002E7144;

void func_0025DD50(s32 value) {
    D_002E7650 = value;
}

void SpecSetExponent(u32 arg0) {
    D_002E7144 = arg0 % 5U;
}
