/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 D_1149FC0;

s32 func_002A6B10(s32 arg0) {
    return *((s32 *) ((arg0 * 4) + ((u8 *) (&D_1149FC0))));
}
