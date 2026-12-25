#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010818C[];
extern u8 D_001082F8[];

void func_01244710(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    v8 = M(s32, a0, 0x120);
    vC = ((*(s32 *)D_001082F8) + ((M(s32, a0, 0x58)) * 0x254));
    (*(s32 (**)(s32, s32, s32))D_0010818C)((a1 + 0x158), 28, 0);
    M(s32, a1, 0x178) = 32;
    M(s32, a1, 0x188) = -0x71c;
    M(s32, a1, 0x18c) = ((M(s32, a0, 0xa8)) + 0x1555);
    M(s32, a1, 0x1b0) = 45;
    M(s32, a1, 0x1c0) = -0x71c;
    M(s32, a1, 0x1c4) = ((M(s32, a0, 0xa8)) - 0x1b05);
    (*(s32 (**)(s32, s32, s32))D_0010818C)((a1 + 0x1c8), 0x2c0, 0);
}
