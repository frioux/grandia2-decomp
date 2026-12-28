/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void func_002A4810(void);
void func_002A5780(void) {
    func_002A4810();
    __asm__ volatile("sync");
}
