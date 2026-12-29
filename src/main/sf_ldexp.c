/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"
#pragma cc 991111-01

s32 *__errno(void);
s32 finitef(f32) __attribute__((const));
f32 scalbnf(f32, s32);

f32 ldexpf(f32 value, s32 exp) {
    if (!finitef(value) || value == 0.0f) return value;
    value = scalbnf(value, exp);
    if (!finitef(value) || value == 0.0f) *__errno() = 34;
    return value;
}
