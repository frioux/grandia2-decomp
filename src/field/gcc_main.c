/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern s32 gMainInitialized;
extern void FieldDoGlobalCtors(void);

/* runs FieldDoGlobalCtors the first time only */
void FieldGccMain(void) {
    if (gMainInitialized == 0) {
        gMainInitialized = 1;
        FieldDoGlobalCtors();
    }
}
