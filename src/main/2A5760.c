/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void iAddIntcHandler(void);
void func_002A5760(void) {
    iAddIntcHandler();
    __asm__ volatile("sync");
}
