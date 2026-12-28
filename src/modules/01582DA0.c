#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01582DA0(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    u8 v20[0x40];
    s32 v60;
    f32 v64;
    s32 v68;
    v10 = a1;
    v14 = (a1 + (a2 * 16));
    while (((u32)v10 < v14)) {
        *(s32 *)v10 = ((-((s32)(((f32)((M(s32, a0, 0x90)) - (M(s32, a0, 0x8c)))) * (((f32)(syRand())) / 32768.0f)))) - (M(s32, a0, 0x8c)));
        v60 = 0;
        v64 = (M(f32, a0, 0x7c) * (((f32)(syRand())) / 32768.0f));
        v68 = 0;
        njUnitMatrix(((u8 *)v20));
        njRotateXYZ(((u8 *)v20), ((s32)((((((f32)(syRand())) / 32768.0f) * 0.5f) + 0.25f) * 16384.0f)), ((s32)((((f32)(syRand())) / 32768.0f) * 65535.0f)), 0);
        njCalcVector(((u8 *)v20), ((u8 *)&v60), (v10 + 4));
        M(f32, v10, 0x4) = (M(f32, v10, 0x4) + *(f32 *)a3);
        M(f32, v10, 0x8) = (M(f32, v10, 0x8) + 5e+01f);
        M(f32, v10, 0xc) = (M(f32, v10, 0xc) + M(f32, a3, 0x8));
        v10 = (v10 + 16);
    }
}
