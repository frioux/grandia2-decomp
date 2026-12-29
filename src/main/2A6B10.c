/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 _sceSifSregs;

s32 sceSifGetSreg(s32 arg0) {
    return *((s32 *) ((arg0 * 4) + ((u8 *) (&_sceSifSregs))));
}
