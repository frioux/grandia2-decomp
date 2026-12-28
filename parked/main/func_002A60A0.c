/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 60 */
#include "common.h"

s32 func_002A60A0(s32 c) {
    while (*(volatile u32 *)0x1000F130 & 0x8000) {
    }
    *(volatile u8 *)0x1000F180 = c;
    return c;
}
