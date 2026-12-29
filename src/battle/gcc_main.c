/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"
#include "battle.h"
#include "btl_actor.h"

extern s32 D_00170974;
extern void func_0015FD90(void);

void func_0015FE40(void) {
    if (D_00170974 == 0) {
        D_00170974 = 1;
        func_0015FD90();
    }
}
