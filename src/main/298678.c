/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

void func_002985C8(void);
void func_00298678(void);
extern s32 D_01149140;
void func_00298678(void) {
    if (D_01149140 == 0) {
        D_01149140 = 1;
        func_002985C8();
    }
}
