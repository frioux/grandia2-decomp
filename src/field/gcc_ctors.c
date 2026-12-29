/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern void (*D_00245700[])(void);

/* calls the static constructors */
void func_00234978(void) {
    unsigned long count = (unsigned long)D_00245700[0];
    u32 i;

    if (count == -1) {
        for (count = 0; D_00245700[count + 1] != 0; count++) {
        }
    }
    do {
        for (i = count; i >= 1; i--) {
            D_00245700[i]();
        }
    } while (0);
}
