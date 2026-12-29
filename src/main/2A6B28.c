/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 D_1149FC0;

s32 sceSifSetSreg(s32 arg0, s32 arg1) {
    *((s32 *) ((arg0 * 4) + ((u8 *) (&D_1149FC0)))) = arg1;
    return arg1;
}
