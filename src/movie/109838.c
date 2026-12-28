/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern void (*D_10CA00[])(void);

void func_00109838(void) {
    unsigned long count = (unsigned long)D_10CA00[0];
    u32 i;

    if (count == -1) {
        for (count = 0; D_10CA00[count + 1] != 0; count++) {
        }
    }
    do {
        for (i = count; i >= 1; i--) {
            D_10CA00[i]();
        }
    } while (0);
}
