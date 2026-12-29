/* func_0015FD38 is third-party library code (libgcc2's __do_global_dtors): see THIRD_PARTY.md. */
#include "common.h"

extern void (**D_001661C0)(void);

void func_0015FD38(void) {
    while (*D_001661C0 != 0) {
        ++D_001661C0;
        (*(D_001661C0 - 1))();
    }
}
