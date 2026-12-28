/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern void (**D_0010ACAC)(void);

void func_00108750(void) {
    while (*D_0010ACAC != 0) {
        ++D_0010ACAC;
        (*(D_0010ACAC - 1))();
    }
}
