/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern s32 gCtorsRun;
extern void EndingDoGlobalCtors(void);

/* runs the static constructors the first time only */
void EndingGccMain(void) {
    if (gCtorsRun == 0) {
        gCtorsRun = 1;
        EndingDoGlobalCtors();
    }
}
