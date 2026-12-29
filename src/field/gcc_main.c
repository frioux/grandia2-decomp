/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern s32 gMainInitialized;
extern void func_00234978(void);

/* runs func_00234978 the first time only */
void func_00234A28(void) {
    if (gMainInitialized == 0) {
        gMainInitialized = 1;
        func_00234978();
    }
}
