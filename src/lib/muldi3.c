/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
/*
 * __muldi3, the 64-bit multiply of GCC's libgcc2.c, as linked into the
 * overlays. Derived from gcc/libgcc2.c, Copyright (C) 1989, 1992-1999 Free
 * Software Foundation, Inc., distributed under the GNU General Public
 * License, version 2 or later, with the exception that lets the compiled
 * file be linked into other programs without restriction. This file stays
 * under that license; see THIRD_PARTY.md.
 */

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

DItype __muldi3(DItype u, DItype v) {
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
