#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_010514F0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 36);
    vC = ((*(s32 *)btlUnitsPtr) + ((M(s32, a0, 0x58)) * 0x254));
    *(s32 *)v8 = 1;
    M(s32, v8, 0x4) = 0;
    M(f32, v8, 0x8) = 1.0f;
    M(f32, v8, 0xc) = 1.0f;
    v10 = UnitPartPosition(*(s32 *)a0, 35);
    M(f32, v8, 0x10) = *(f32 *)v10;
    M(f32, v8, 0x14) = (M(f32, v10, 0x4) + 2e+01f);
    M(f32, v8, 0x18) = M(f32, v10, 0x8);
    M(s32, v8, 0x38) = ((s32)((((double)(atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
    M(s32, v8, 0x3c) = 0;
    M(s32, v8, 0x28) = 0;
    M(s32, v8, 0x40) = 0xe400;
    M(s32, v8, 0x34) = 0;
    v14 = (v8 + 68);
    v10 = 0;
    while (v10 < 4) {
        *(f32 *)v14 = M(f32, v8, 0x10);
        M(f32, v14, 0x4) = M(f32, v8, 0x14);
        M(f32, v14, 0x8) = M(f32, v8, 0x18);
        M(s32, v14, 0x10) = M(s32, v8, 0x38);
        M(f32, v14, 0x1c) = M(f32, v8, 0xc);
        M(s32, v14, 0x14) = M(s32, v8, 0x3c);
        M(s32, v14, 0x18) = M(s32, v8, 0x40);
        M(f32, v14, 0xc) = M(f32, v8, 0x34);
        v10 = (v10 + 1);
        v14 = (v14 + 32);
    }
}
