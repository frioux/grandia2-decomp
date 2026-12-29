/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void _iEnableIntc(void);
void iEnableIntc(void) {
    _iEnableIntc();
    __asm__ volatile("sync");
}
