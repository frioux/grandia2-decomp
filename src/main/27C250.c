/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 D_003F8980;

s32 func_0027C250(u32 arg0) {
    if (arg0 < 0xAU) {
        return *((s32 *) ((arg0 * 4) + ((u8 *) (&D_003F8980))));
    }
    return 0;
}
