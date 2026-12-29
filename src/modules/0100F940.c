/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"
#pragma O2

extern void __pack_f_m100(s32);
extern void __unpack_f_m100(f32 *, s32 *);
extern s32 __fpadd_parts_f_m100(s32 *, s32 *, s32 *);

void __subsf3_m100(f32 fparg0, f32 fparg1) {
    u8 sp[64];
    *((f32 *) (sp + 0x30)) = fparg0;
    *((f32 *) (sp + 0x34)) = fparg1;
    __unpack_f_m100(sp + 0x30, sp);
    __unpack_f_m100(sp + 0x34, sp + 0x10);
    *((s32 *) (sp + 0x14)) ^= 1;
    __pack_f_m100(__fpadd_parts_f_m100(sp, sp + 0x10, sp + 0x20));
    NO_TAIL_CALL();
}
