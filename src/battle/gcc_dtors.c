/* __do_global_dtors is third-party library code (libgcc2's __do_global_dtors): see THIRD_PARTY.md. */
#include "common.h"

extern void (**D_001661C0)(void);

void __do_global_dtors(void) {
    while (*D_001661C0 != 0) {
        ++D_001661C0;
        (*(D_001661C0 - 1))();
    }
}
