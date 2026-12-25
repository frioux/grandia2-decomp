#include "common.h"

extern s32 SifGetReg(s32);

s32 func_002A9AE0(void) {
    s32 temp_new;
    temp_new = SifGetReg(4) & 0x10000;
    return temp_new != 0;
}
