#include "common.h"

typedef s32 SItype;
typedef u32 USItype;
typedef s64 DItype;
typedef double DFtype;
DFtype __floatdidf(DItype u) {
    DFtype d;

    d = (SItype)(u >> 32);
    d *= (((u64)1) << (32 / 2));
    d *= (((u64)1) << (32 / 2));
    d += (USItype)(u & ((((u64)1) << 32) - 1));

    return d;
}
