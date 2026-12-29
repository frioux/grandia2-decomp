/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void _iDisableIntc(void);
void iDisableIntc(void) {
    _iDisableIntc();
    __asm__ volatile("sync");
}
