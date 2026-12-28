#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_011B3090(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 28);
    *(s32 *)v4 = 1;
    M(f32, v4, 0x4) = 1.0f;
    M(f32, v4, 0x8) = 2e+01f;
    v8 = UnitPartPosition(*(s32 *)a0, 4);
    M(f32, v4, 0xc) = *(f32 *)v8;
    M(f32, v4, 0x10) = M(f32, v8, 0x4);
    M(f32, v4, 0x14) = M(f32, v8, 0x8);
    v8 = UnitPartPosition(M(s32, a0, 0x58), 1);
    M(f32, v4, 0x18) = (*(f32 *)v8 - M(f32, v4, 0xc));
    M(f32, v4, 0x1c) = (M(f32, v8, 0x4) - M(f32, v4, 0x10));
    M(f32, v4, 0x20) = (M(f32, v8, 0x8) - M(f32, v4, 0x14));
    M(f32, v4, 0x28) = njScalor((v4 + 24));
    njUnitVector((v4 + 24));
    M(s32, v4, 0x24) = ((s32)((((double)(atan2f(M(f32, v4, 0x18), M(f32, v4, 0x20)))) * 65536.0) / 6.283184));
    M(f32, v4, 0x18) = (M(f32, v4, 0x18) * M(f32, v4, 0x8));
    M(f32, v4, 0x1c) = (M(f32, v4, 0x1c) * M(f32, v4, 0x8));
    M(f32, v4, 0x20) = (M(f32, v4, 0x20) * M(f32, v4, 0x8));
    M(f32, v4, 0x1c) = (M(f32, v4, 0x1c) + 4.0f);
}
