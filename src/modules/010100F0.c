/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#pragma O2
#include "common.h"

typedef int DItype __attribute__((mode(DI)));
typedef int SItype __attribute__((mode(SI)));
typedef unsigned int USItype __attribute__((mode(SI)));
typedef union {
    struct {
        SItype low;
        SItype high;
    } s;
    DItype ll;
} DIunion;
DItype func_010100F0(DItype u, DItype v) {
    DIunion w;
    DIunion uu;
    DIunion vv;
    DIunion product;
    uu.ll = u;
    vv.ll = v;
    __asm__ ("multu %2,%3" : "=l" (product.s.low), "=h" (product.s.high)
             : "d" ((USItype)uu.s.low), "d" ((USItype)vv.s.low));
    w.ll = product.ll;
    w.s.high += ((USItype)uu.s.low * (USItype)vv.s.high
                 + (USItype)uu.s.high * (USItype)vv.s.low);
    return w.ll;
}
