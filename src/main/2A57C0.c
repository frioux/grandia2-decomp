/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void func_002A4830(void);
void func_002A57C0(void) {
    func_002A4830();
    __asm__ volatile("sync");
}
