/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void _iReleaseAlarm(void);
void iReleaseAlarm(void) {
    _iReleaseAlarm();
    __asm__ volatile("sync");
}
