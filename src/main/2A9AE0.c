/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 SifGetReg(s32);

s32 sceSifIsAliveIop(void) {
    s32 flag;
    flag = SifGetReg(4) & 0x10000;
    return flag != 0;
}
