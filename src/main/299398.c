/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

void __make_fp(s32, s32, s32, s32);
void dptofp(s64);
typedef struct {
    s32 a, b, c;
    s64 v;
} T;
void __unpack_d(s64 *, T *);
void dptofp(s64 arg0) {
    T t;
    s64 x;
    s32 r;

    x = arg0;
    __unpack_d(&x, &t);
    r = t.v >> 30;
    if (t.v & 0x3FFFFFFF) {
        r |= 1;
    }
    __make_fp(t.a, t.b, t.c, r);
}
