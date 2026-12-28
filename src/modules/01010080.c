/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"
#pragma O2
#include "battle.h"

extern void func_0100F510(void *);

typedef struct {
    s32 a, b, c, d;
} Args1616C8;

void func_01010080(s32 a, s32 b, s32 c, s32 d) {
    Args1616C8 args;

    args.a = a;
    args.b = b;
    args.c = c;
    args.d = d;
    func_0100F510(&args);
}
