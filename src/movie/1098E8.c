/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern s32 D_0010D1F8;
extern void func_00109838(void);

void func_001098E8(void) {
    if (D_0010D1F8 == 0) {
        D_0010D1F8 = 1;
        func_00109838();
    }
}
