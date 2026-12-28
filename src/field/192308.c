#include "common.h"

extern u8 *gScriptVars;

void EvtScnrFlagSet(u16 flag, s32 value) {
    u32 byte = flag >> 3;
    s32 shift = ~flag & 7;

    gScriptVars[byte] &= ~(1 << shift);
    gScriptVars[byte] |= (value & 1) << shift;
}
