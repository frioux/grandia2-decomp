#include "common.h"

extern u8 *D_00236E28;

void ScriptFlagSet(u16 flag, s32 value) {
    u32 byte = flag >> 3;
    s32 shift = ~flag & 7;

    D_00236E28[byte] &= ~(1 << shift);
    D_00236E28[byte] |= (value & 1) << shift;
}
