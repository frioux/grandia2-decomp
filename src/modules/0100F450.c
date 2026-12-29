/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"
#pragma O2

extern void __pack_d_m100(void *);
extern void __unpack_d_m100(s64 *, void *);

void __negdf2_m100(s64 arg0) {
    u8 sp[0x30];
    *((s64 *) (sp + 0x20)) = arg0;
    __unpack_d_m100(sp + 0x20, sp);
    *((s32 *) (sp + 0x4)) = (*((s32 *) (sp + 0x4))) == 0;
    __pack_d_m100(sp);
}
