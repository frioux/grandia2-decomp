/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"
#pragma O2
#include "battle.h"

extern void __pack_f_m100(void *);

typedef struct {
    s32 a, b, c, d;
} Args1616C8;

void __make_fp_m100(s32 a, s32 b, s32 c, s32 d) {
    Args1616C8 args;

    args.a = a;
    args.b = b;
    args.c = c;
    args.d = d;
    __pack_f_m100(&args);
}
