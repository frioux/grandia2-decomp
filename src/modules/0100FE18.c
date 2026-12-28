/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"
#pragma O2

extern void func_0100F620(u32 *, void *);
extern s32 func_0100FD00(void *, void *);

void func_0100FE18(f32 fparg0, f32 fparg1) {
    u8 sp[48];
    *((f32 *) (sp + 0x20)) = fparg0;
    *((f32 *) (sp + 0x24)) = fparg1;
    func_0100F620((u32 *) (sp + 0x20), sp);
    func_0100F620((u32 *) (sp + 0x24), sp + 0x10);
    func_0100FD00(sp, sp + 0x10);
    NO_TAIL_CALL();
}
