/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern s32 D_0018F120;
extern void func_00185FF0(void);

/* runs func_00185FF0 the first time only */
void func_001860A0(void) {
    if (D_0018F120 == 0) {
        D_0018F120 = 1;
        func_00185FF0();
    }
}
