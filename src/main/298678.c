/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

void __do_global_ctors(void);
void __main(void);
extern s32 __main_initialized;
void __main(void) {
    if (__main_initialized == 0) {
        __main_initialized = 1;
        __do_global_ctors();
    }
}
