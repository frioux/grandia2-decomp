/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern s32 _strtod_r(s32, s32, s32);
extern s32 _impure_ptr;

s32 func_0029DCB8(s32 arg0, s32 arg1) {
    return _strtod_r(_impure_ptr, arg0, arg1);
}
