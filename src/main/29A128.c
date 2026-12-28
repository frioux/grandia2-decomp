/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern s32 _calloc_r(s32, s32, s32);
extern s32 _impure_ptr;

s32 func_0029A128(s32 arg0, s32 arg1) {
    return _calloc_r(_impure_ptr, arg0, arg1);
}
