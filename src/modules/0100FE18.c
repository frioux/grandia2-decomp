/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"
#pragma O2

extern void __unpack_f_m100(u32 *, void *);
extern s32 __fpcmp_parts_f_m100(void *, void *);

void __cmpsf2_m100(f32 fparg0, f32 fparg1) {
    u8 sp[48];
    *((f32 *) (sp + 0x20)) = fparg0;
    *((f32 *) (sp + 0x24)) = fparg1;
    __unpack_f_m100((u32 *) (sp + 0x20), sp);
    __unpack_f_m100((u32 *) (sp + 0x24), sp + 0x10);
    __fpcmp_parts_f_m100(sp, sp + 0x10);
    NO_TAIL_CALL();
}
