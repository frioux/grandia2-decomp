/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"
#pragma O2

extern void __pack_f_m100(void *);
extern void __unpack_f_m100(f32 *, void *);

void __negsf2_m100(f32 fparg0) {
    u8 sp[32];
    *((f32 *) (sp + 0x10)) = fparg0;
    __unpack_f_m100(sp + 0x10, sp);
    *((s32 *) (sp + 0x4)) = (*((s32 *) (sp + 0x4))) == 0;
    __pack_f_m100(sp);
    NO_TAIL_CALL();
}
