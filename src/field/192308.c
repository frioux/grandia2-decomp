#include "common.h"

extern s32 gScriptVars;

void EvtScnrFlagSet(s32 arg0, s32 arg1) {
    s32 temp_v1;
    u32 temp_a0;
    u32 temp_a0_2;
    u8 *temp_a3;
    u8 *temp_v1_2;

    temp_a0 = arg0 & 0xFFFF;
    temp_a0_2 = temp_a0 >> 3;
    temp_v1 = ~temp_a0 & 7;
    temp_a3 = gScriptVars + temp_a0_2;
    *temp_a3 &= ~(1 << temp_v1);
    temp_v1_2 = gScriptVars + temp_a0_2;
    *temp_v1_2 |= (arg1 & 1) << temp_v1;
}
