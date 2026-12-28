/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern void dptofp(s32);
extern s32 func_0029DCB8();

void func_0029DCE8(void) {
    dptofp(func_0029DCB8());
    NO_TAIL_CALL();
}
