/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"
#include "battle.h"

extern s32 func_0015FAC8();
extern void (**D_0023BCD4)(void);

void __do_global_dtors(void) {
    while (*D_0023BCD4 != 0) {
        ++D_0023BCD4;
        (*(D_0023BCD4 - 1))();
    }
}
