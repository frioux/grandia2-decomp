#pragma O2
/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

u64 func_017F4268(f32);
s64 func_017F4228(f32 a) {
    if (a < 0)
        return -func_017F4268(-a);
    return func_017F4268(a);
}
