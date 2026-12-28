/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 295 */
#pragma nosched
/* volatile in delay slots */
#include "common.h"

void _sceWaitVSync(void) {
    *(volatile u32 *)0x1000F000 = 4;
    while (!(*(volatile u32 *)0x1000F000 & 4)) {
    }
    *(volatile u32 *)0x1000F000 = 4;
}
