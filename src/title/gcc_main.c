/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern s32 gCtorsRun;
extern void TitleDoGlobalCtors(void);

/* runs TitleDoGlobalCtors the first time only */
void TitleGccMain(void) {
    if (gCtorsRun == 0) {
        gCtorsRun = 1;
        TitleDoGlobalCtors();
    }
}
