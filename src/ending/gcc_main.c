/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern s32 gCtorsRun;
extern void func_0017DFC8(void);

/* runs the static constructors the first time only */
void func_0017E078(void) {
    if (gCtorsRun == 0) {
        gCtorsRun = 1;
        func_0017DFC8();
    }
}
