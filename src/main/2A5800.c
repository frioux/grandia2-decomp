/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void _iReleaseAlarm(void);
void func_002A5800(void) {
    _iReleaseAlarm();
    __asm__ volatile("sync");
}
