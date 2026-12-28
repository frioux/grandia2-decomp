/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"
#include "battle.h"

extern void func_0015FF90(s64 *, void *);

typedef struct {
    s32 a;
    s32 sign;
    s32 pad[6];
} Num160A98;
extern void __pack_d(void *);
typedef struct {
    s32 a, b, c;
    s32 pad;
    s64 d;
} Args160AD0;


void func_00299368(s32 a, s32 b, s32 c, s64 d) {
    Args160AD0 args;

    args.a = a;
    args.b = b;
    args.c = c;
    args.d = d;
    __pack_d(&args);
}
