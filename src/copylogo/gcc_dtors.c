/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern void (**gDtorNext)(void);

void __do_global_dtors(void) {
    while (*gDtorNext != 0) {
        ++gDtorNext;
        (*(gDtorNext - 1))();
    }
}
