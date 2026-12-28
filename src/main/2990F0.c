/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

void __unpack_d(s64 *, void *);
void __fpcmp_parts_d(void *, void *);
void dpcmp(s64 arg0, s64 arg1) {
    u8 a[32];
    u8 b[32];
    __unpack_d(&arg0, a);
    __unpack_d(&arg1, b);
    __fpcmp_parts_d(a, b);
}
