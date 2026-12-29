/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 160 */
#include "common.h"

/* volatile in delay slots */

s32 sceDmaPutStallAddr(u32 arg0) {
    s32 old = *(volatile s32 *)0x1000E060;
    if (arg0 != 0xFFFFFFFF) {
        *(volatile s32 *)0x1000E060 = arg0;
    }
    return old;
}
