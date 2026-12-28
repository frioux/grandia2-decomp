/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern void _malloc_r(s32, s32);
extern s32 _impure_ptr;

void func_0029A3E8(s32 arg0) {
    _malloc_r(_impure_ptr, arg0);
    NO_TAIL_CALL();
}
