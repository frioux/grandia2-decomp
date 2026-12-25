#include "common.h"

extern s8 D_00400DF1;

s32 func_0029DF80(s32 arg0) {
    return (!((*(arg0 + (&D_00400DF1))) & 2)) ? (arg0) : (arg0 - 0x20);
}
