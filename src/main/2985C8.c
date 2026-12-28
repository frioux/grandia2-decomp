/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern void (*D_00401AC8[])(void);

void func_002985C8(void) {
    unsigned long count = (unsigned long)D_00401AC8[0];
    u32 i;

    if (count == -1) {
        for (count = 0; D_00401AC8[count + 1] != 0; count++) {
        }
    }
    do {
        for (i = count; i >= 1; i--) {
            D_00401AC8[i]();
        }
    } while (0); /* a loop body here gives the disc's block layout */
}
