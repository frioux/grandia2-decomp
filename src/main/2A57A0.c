/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void _iEnableDmac(void);
void iEnableDmac(void) {
    _iEnableDmac();
    __asm__ volatile("sync");
}
