/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"
#include "battle.h"

extern s32 D_00249A10;
extern void func_00234978(void);

void func_00234A28(void) {
    if (D_00249A10 == 0) {
        D_00249A10 = 1;
        func_00234978();
    }
}
