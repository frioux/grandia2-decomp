/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern s32 D_0010AE1C;
extern void func_001087A8(void);

void func_00108858(void) {
    if (D_0010AE1C == 0) {
        D_0010AE1C = 1;
        func_001087A8();
    }
}
