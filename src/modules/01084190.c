#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_01084190(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 28);
    *(s32 *)v8 = 1;
    M(s32, v8, 0x4) = 0;
    M(f32, v8, 0x8) = (M(f32, (((M(s32, a0, 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x70) * 0.01f);
    M(f32, v8, 0xc) = (func_00118688(M(s32, a0, 0x58)) * 0.01f);
    M(s32, v8, 0x1c) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    vC = UnitPartPosition(M(s32, a0, 0x58), 1);
    M(f32, v8, 0x10) = *(f32 *)vC;
    M(s32, v8, 0x14) = 0;
    M(f32, v8, 0x18) = M(f32, vC, 0x8);
}
