#include "common.h"

extern s32 D_0023B180;
extern s32 D_0023B25C;

s32 func_00222690(s32 arg0) {
    D_0023B180 = 0x64;
    D_0023B25C = arg0;
    return arg0 + 0xFA0;
}
