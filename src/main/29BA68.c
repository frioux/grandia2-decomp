/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern s32 _realloc_r(s32, s32, s32);
extern s32 _impure_ptr;

s32 func_0029BA68(s32 arg0, s32 arg1) {
    return _realloc_r(_impure_ptr, arg0, arg1);
}
