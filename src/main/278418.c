#include "common.h"

s32 func_00278418(u8 *p) {
    return *(s32 *)(p + 0xA8);
}

s32 func_00278420(void *arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = *(s32 *)((u8 *)(arg0) + 0xA8);
    *(s32 *)((u8 *)(arg0) + 0xA8) = arg1;
    return temp_v0;
}

typedef struct {
    s64 a, b;
    s32 c, d;
} M;
extern u8 D_003F36E0[];
extern void func_00279958(u8 *, M *);

void func_00278430(u8 *s, s64 a, s64 b, s32 c, s32 d) {
    M m;

    m.a = a;
    m.b = b;
    m.c = c - *(s32 *)(s + 0x48);
    m.d = d;
    func_00279958(D_003F36E0, &m);
}
