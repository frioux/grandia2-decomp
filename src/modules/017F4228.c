#pragma O2
/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

u64 __fixunssfdi_m17F(f32);
s64 __fixsfdi_m17F(f32 a) {
    if (a < 0)
        return -__fixunssfdi_m17F(-a);
    return __fixunssfdi_m17F(a);
}
