/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"
#pragma O2

extern void func_0100E818(void *);
extern void func_0100E948(s64 *, void *);

void func_0100F450(s64 arg0) {
    u8 sp[0x30];
    *((s64 *) (sp + 0x20)) = arg0;
    func_0100E948(sp + 0x20, sp);
    *((s32 *) (sp + 0x4)) = (*((s32 *) (sp + 0x4))) == 0;
    func_0100E818(sp);
}
