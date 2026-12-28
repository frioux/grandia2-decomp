/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"
#pragma O2

extern void func_0100F510(s32);
extern void func_0100F620(f32 *, s32 *);
extern s32 func_0100F6B0(s32 *, s32 *, s32 *);

void func_0100F940(f32 fparg0, f32 fparg1) {
    u8 sp[64];
    *((f32 *) (sp + 0x30)) = fparg0;
    *((f32 *) (sp + 0x34)) = fparg1;
    func_0100F620(sp + 0x30, sp);
    func_0100F620(sp + 0x34, sp + 0x10);
    *((s32 *) (sp + 0x14)) ^= 1;
    func_0100F510(func_0100F6B0(sp, sp + 0x10, sp + 0x20));
    NO_TAIL_CALL();
}
