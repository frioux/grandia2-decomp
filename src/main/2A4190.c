/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern s32 _strtoul_r(s32, s32, s32, s32);
extern s32 _impure_ptr;

s32 strtoul(s32 arg0, s32 arg1, s32 arg2) {
    return _strtoul_r(_impure_ptr, arg0, arg1, arg2);
}
