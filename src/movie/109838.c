/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern void (*gCtorList[])(void);

void __do_global_ctors(void) {
    unsigned long count = (unsigned long)gCtorList[0];
    u32 i;

    if (count == -1) {
        for (count = 0; gCtorList[count + 1] != 0; count++) {
        }
    }
    do {
        for (i = count; i >= 1; i--) {
            gCtorList[i]();
        }
    } while (0);
}
