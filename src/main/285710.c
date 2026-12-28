/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern u8 D_003F8A90[];

u8 *sceGsGetGParam(void) {
    return D_003F8A90;
}
