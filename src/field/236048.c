/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

#pragma O2

extern void func_00235850(u32 *, void *);
extern s32 func_00235F30(void *, void *);

void func_00236048(f32 fparg0, f32 fparg1) {
    u8 sp[48];
    *((f32 *) (sp + 0x20)) = fparg0;
    *((f32 *) (sp + 0x24)) = fparg1;
    func_00235850((u32 *) (sp + 0x20), sp);
    func_00235850((u32 *) (sp + 0x24), sp + 0x10);
    func_00235F30(sp, sp + 0x10);
    NO_TAIL_CALL();
}
