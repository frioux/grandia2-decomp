/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern s32 gCtorsRun;
extern void func_00185FF0(void);

/* runs func_00185FF0 the first time only */
void func_001860A0(void) {
    if (gCtorsRun == 0) {
        gCtorsRun = 1;
        func_00185FF0();
    }
}
