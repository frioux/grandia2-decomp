/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"
#pragma O2

extern void __make_dp_m100(s32, s32, s32, u64);
extern void __unpack_f_m100(f32 *, void *);

void __extendsfdf2_m100(f32 fparg0) {
    u8 sp[32];
    *((f32 *) (sp + 0x10)) = fparg0;
    __unpack_f_m100(sp + 0x10, sp);
    __make_dp_m100(*((s32 *) (sp + 0x0)), *((s32 *) (sp + 0x4)), *((s32 *) (sp + 0x8)), ((u64) (((s64) (*((s32 *) (sp + 0xC)))) << 0x20)) >> 2);
    NO_TAIL_CALL();
}
