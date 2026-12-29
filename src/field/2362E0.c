/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

#pragma O2

extern void func_002356B8(s32, s32, s32, u64);
extern void func_00235850(f32 *, void *);

void __extendsfdf2(f32 fparg0) {
    u8 sp[32];
    *((f32 *) (sp + 0x10)) = fparg0;
    func_00235850(sp + 0x10, sp);
    func_002356B8(*((s32 *) (sp + 0x0)), *((s32 *) (sp + 0x4)), *((s32 *) (sp + 0x8)), ((u64) (((s64) (*((s32 *) (sp + 0xC)))) << 0x20)) >> 2);
    NO_TAIL_CALL();
}
