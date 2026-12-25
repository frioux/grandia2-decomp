#include "common.h"
#include "battle.h"

extern void func_002993F0(void *);

typedef struct {
    s32 a, b, c, d;
} Args1616C8;

void func_00299F60(s32 a, s32 b, s32 c, s32 d) {
    Args1616C8 args;

    args.a = a;
    args.b = b;
    args.c = c;
    args.d = d;
    func_002993F0(&args);
}
