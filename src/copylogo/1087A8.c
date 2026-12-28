/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern void (*D_10AD80[])(void);

void func_001087A8(void) {
    unsigned long count = (unsigned long)D_10AD80[0];
    u32 i;

    if (count == -1) {
        for (count = 0; D_10AD80[count + 1] != 0; count++) {
        }
    }
    do {
        for (i = count; i >= 1; i--) {
            D_10AD80[i]();
        }
    } while (0);
}
