/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void func_002A4850(void);
void func_002A5800(void) {
    func_002A4850();
    __asm__ volatile("sync");
}
