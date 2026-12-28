/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void _iEnableDmac(void);
void func_002A57A0(void) {
    _iEnableDmac();
    __asm__ volatile("sync");
}
