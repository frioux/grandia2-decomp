/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

#pragma O2

extern void func_00235740(s32);
extern void func_00235850(f32 *, s32 *);
extern s32 func_002358E0(s32 *, s32 *, s32 *);

void func_00235B70(f32 fparg0, f32 fparg1) {
    u8 sp[64];
    *((f32 *) (sp + 0x30)) = fparg0;
    *((f32 *) (sp + 0x34)) = fparg1;
    func_00235850(sp + 0x30, sp);
    func_00235850(sp + 0x34, sp + 0x10);
    *((s32 *) (sp + 0x14)) ^= 1;
    func_00235740(func_002358E0(sp, sp + 0x10, sp + 0x20));
    NO_TAIL_CALL();
}
