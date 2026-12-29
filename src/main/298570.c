/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"
#include "battle.h"

extern s32 func_0015FAC8();
extern void (**__do_global_dtors_p)(void);

void __do_global_dtors(void) {
    while (*__do_global_dtors_p != 0) {
        ++__do_global_dtors_p;
        (*(__do_global_dtors_p - 1))();
    }
}
