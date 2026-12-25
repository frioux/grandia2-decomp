#include "common.h"
#include "battle.h"

extern void func_0015FF90(s64 *, void *);
typedef struct {
    s32 a;
    s32 sign;
    s32 pad[6];
} Num160A98;
extern void func_0015FE60(void *);
typedef struct {
    s32 a, b, c;
    s32 pad;
    s64 d;
} Args160AD0;

void func_00160A98(s64 value) {
    s64 in = value;
    Num160A98 n;

    func_0015FF90(&in, &n);
    n.sign = n.sign == 0;
    func_0015FE60(&n);
}

void func_00160AD0(s32 a, s32 b, s32 c, s64 d) {
    Args160AD0 args;

    args.a = a;
    args.b = b;
    args.c = c;
    args.d = d;
    func_0015FE60(&args);
}
