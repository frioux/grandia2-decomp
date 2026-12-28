/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern void (*D_00183100[])(void);

void func_0017DFC8(void) {
    unsigned long count = (unsigned long)D_00183100[0];
    u32 i;

    if (count == -1) {
        for (count = 0; D_00183100[count + 1] != 0; count++) {
        }
    }
    do {
        for (i = count; i >= 1; i--) {
            D_00183100[i]();
        }
    } while (0);
}
