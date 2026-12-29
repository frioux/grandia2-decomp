/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern s32 gCtorsRun;
extern void __do_global_ctors(void);

void __main(void) {
    if (gCtorsRun == 0) {
        gCtorsRun = 1;
        __do_global_ctors();
    }
}
