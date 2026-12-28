/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"
#include "battle.h"

extern s32 func_0015FAC8();
extern void (**D_003F9FB4)(void);

void func_00298570(void) {
    while (*D_003F9FB4 != 0) {
        ++D_003F9FB4;
        (*(D_003F9FB4 - 1))();
    }
}
