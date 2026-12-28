#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_019F9550(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 60);
    *(s32 *)v8 = 1;
    M(s32, v8, 0x4) = 0;
    M(f32, v8, 0x8) = (M(f32, (((M(s32, a0, 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x80) - (njSin(M(s32, a0, 0xa8)) * 1.5e+02f));
    M(f32, v8, 0xc) = 0.1f;
    M(f32, v8, 0x10) = (M(f32, (((M(s32, a0, 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x88) - (njCos(M(s32, a0, 0xa8)) * 1.5e+02f));
    M(s32, v8, 0x14) = M(s32, a0, 0xa8);
    M(s32, v8, 0x18) = 0;
    M(f32, M(s32, v4, 0x2c), 0x8) = M(f32, M(s32, v4, 0x34), 0x8) = M(f32, M(s32, v4, 0x1c), 0x8) = M(f32, v8, 0x8);
    M(f32, M(s32, v4, 0x2c), 0xc) = M(f32, M(s32, v4, 0x34), 0xc) = M(f32, M(s32, v4, 0x1c), 0xc) = M(f32, v8, 0xc);
    M(f32, M(s32, v4, 0x2c), 0x10) = M(f32, M(s32, v4, 0x34), 0x10) = M(f32, M(s32, v4, 0x1c), 0x10) = M(f32, v8, 0x10);
    M(s32, M(s32, v4, 0x2c), 0x18) = M(s32, M(s32, v4, 0x34), 0x18) = M(s32, M(s32, v4, 0xc), 0x18) = M(s32, M(s32, v4, 0x14), 0x18) = M(s32, M(s32, v4, 0x1c), 0x18) = M(s32, v8, 0x14);
    M(f32, M(s32, v4, 0x2c), 0x20) = M(f32, M(s32, v4, 0x2c), 0x24) = M(f32, M(s32, v4, 0x2c), 0x28) = 1.01f;
    M(f32, v8, 0x1c) = 1.0f;
    M(f32, v8, 0x20) = 1.0f;
    vC = UnitPartPosition(*(s32 *)a0, 56);
    M(f32, M(s32, v4, 0xc), 0x8) = M(f32, M(s32, v4, 0x14), 0x8) = *(f32 *)vC;
    M(f32, M(s32, v4, 0xc), 0xc) = M(f32, M(s32, v4, 0x14), 0xc) = 0.1f;
    M(f32, M(s32, v4, 0xc), 0x10) = M(f32, M(s32, v4, 0x14), 0x10) = M(f32, vC, 0x8);
}
