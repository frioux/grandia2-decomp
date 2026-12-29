/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

#pragma O2

extern void func_00234A48(s32);
extern void func_00234B78(s64 *, s32 *);
extern s32 __fpadd_parts_d(s32 *, s32 *, s32 *);

void __subdf3(s64 arg0, s64 arg1) {
    u8 sp[0x70];
    *((s64 *) (sp + 0x60)) = arg0;
    *((s64 *) (sp + 0x68)) = arg1;
    func_00234B78(sp + 0x60, sp);
    func_00234B78(sp + 0x68, sp + 0x20);
    *((s32 *) (sp + 0x24)) ^= 1;
    func_00234A48(__fpadd_parts_d(sp, sp + 0x20, sp + 0x40));
}
