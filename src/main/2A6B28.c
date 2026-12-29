/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 _sceSifSregs;

s32 sceSifSetSreg(s32 arg0, s32 arg1) {
    *((s32 *) ((arg0 * 4) + ((u8 *) (&_sceSifSregs)))) = arg1;
    return arg1;
}
