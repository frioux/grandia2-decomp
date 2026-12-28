/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void _iEnableIntc(void);
void func_002A5760(void) {
    _iEnableIntc();
    __asm__ volatile("sync");
}
