/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern void (**gDtorListPtr)(void);

void __do_global_dtors(void) {
    while (*gDtorListPtr != 0) {
        ++gDtorListPtr;
        (*(gDtorListPtr - 1))();
    }
}
