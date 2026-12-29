#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_01244710(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    v8 = M(s32, a0, 0x120);
    vC = ((*(s32 *)btlUnitsPtr) + ((M(s32, a0, 0x58)) * 0x254));
    UtilFillWords((a1 + 0x158), 28, 0);
    M(s32, a1, 0x178) = 32;
    M(s32, a1, 0x188) = -0x71c;
    M(s32, a1, 0x18c) = ((M(s32, a0, 0xa8)) + 0x1555);
    M(s32, a1, 0x1b0) = 45;
    M(s32, a1, 0x1c0) = -0x71c;
    M(s32, a1, 0x1c4) = ((M(s32, a0, 0xa8)) - 0x1b05);
    UtilFillWords((a1 + 0x1c8), 0x2c0, 0);
}
