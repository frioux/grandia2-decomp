/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern void (*D_0016C280[])(void);

void func_0015FD90(void) {
    unsigned long count = (unsigned long)D_0016C280[0];
    u32 i;

    if (count == -1) {
        for (count = 0; D_0016C280[count + 1] != 0; count++) {
        }
    }
    do {
        for (i = count; i >= 1; i--) {
            D_0016C280[i]();
        }
    } while (0);
}
