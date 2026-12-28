/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

void func_00299368(s32, s32, s32, s64);
void __extendsfdf2(f32);
void __unpack_f(f32 *, u32 *);

void __extendsfdf2(f32 arg0) {
    u32 s[4];
    f32 x;
    u32 *p = s;
    x = arg0;
    __unpack_f(&x, p);
    func_00299368(p[0], p[1], p[2], ((u64) p[3]) << 30);
    NO_TAIL_CALL();
}
