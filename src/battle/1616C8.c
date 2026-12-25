#include "common.h"
#include "battle.h"

extern void func_00160B58(void *);
typedef struct {
    s32 a, b, c, d;
} Args1616C8;

void func_001616C8(s32 a, s32 b, s32 c, s32 d) {
    Args1616C8 args;

    args.a = a;
    args.b = b;
    args.c = c;
    args.d = d;
    func_00160B58(&args);
}
