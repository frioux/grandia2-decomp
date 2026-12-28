#pragma O2
/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

typedef s32 SItype;
typedef u32 USItype;
typedef s64 DItype;
typedef double DFtype;
DFtype func_017F4360(DItype u) {
    DFtype d;

    d = (SItype)(u >> 32);
    d *= (((u64)1) << (32 / 2));
    d *= (((u64)1) << (32 / 2));
    d += (USItype)(u & ((((u64)1) << 32) - 1));

    return d;
}
