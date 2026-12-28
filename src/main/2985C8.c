/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern void (*__CTOR_LIST__[])(void);

void __do_global_ctors(void) {
    unsigned long count = (unsigned long)__CTOR_LIST__[0];
    u32 i;

    if (count == -1) {
        for (count = 0; __CTOR_LIST__[count + 1] != 0; count++) {
        }
    }
    do {
        for (i = count; i >= 1; i--) {
            __CTOR_LIST__[i]();
        }
    } while (0); /* a loop body here gives the disc's block layout */
}
