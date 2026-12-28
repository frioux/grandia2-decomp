/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void _iDisableDmac(void);
void func_002A57C0(void) {
    _iDisableDmac();
    __asm__ volatile("sync");
}
