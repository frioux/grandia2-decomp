/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

#pragma O2

extern void func_00235740(void *);
extern void func_00235850(f32 *, void *);

void func_00236278(f32 fparg0) {
    u8 sp[32];
    *((f32 *) (sp + 0x10)) = fparg0;
    func_00235850(sp + 0x10, sp);
    *((s32 *) (sp + 0x4)) = (*((s32 *) (sp + 0x4))) == 0;
    func_00235740(sp);
    NO_TAIL_CALL();
}
