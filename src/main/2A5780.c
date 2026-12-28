/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void _iDisableIntc(void);
void func_002A5780(void) {
    _iDisableIntc();
    __asm__ volatile("sync");
}
