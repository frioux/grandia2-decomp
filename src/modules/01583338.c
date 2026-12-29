#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01583338(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 pad10;
    f32 v14;
    s32 v18;
    s32 v1C;
    u8 v20[0x40];
    s32 v60;
    f32 v64;
    s32 v68;
    v18 = a1;
    v1C = (s32)((u8 *)&((struct { u8 b[28]; } *)a1)[a2]);
    while (((u32)v18 < v1C)) {
        v60 = 0;
        v64 = ((((f32)(syRand())) / 32768.0f) * M(f32, a0, 0x7c));
        v68 = 0;
        njUnitMatrix(((u8 *)v20));
        njRotateXYZ(((u8 *)v20), ((s32)((((f32)(syRand())) / 32768.0f) * 12288.0f)), ((s32)((((f32)(syRand())) / 32768.0f) * 65535.0f)), 0);
        njCalcVector(((u8 *)v20), ((u8 *)&v60), (v18 + 4));
        njMemCopy4((v18 + 16), (v18 + 4), 3);
        njUnitVector((v18 + 16));
        v14 = (((((f32)(syRand())) / 32768.0f) * 2.0f) + 1.0f);
        M(f32, v18, 0x10) = (M(f32, v18, 0x10) * v14);
        M(f32, v18, 0x14) = (M(f32, v18, 0x14) * v14);
        M(f32, v18, 0x18) = (M(f32, v18, 0x18) * v14);
        M(f32, v18, 0x4) = (M(f32, v18, 0x4) + *(f32 *)a3);
        M(f32, v18, 0x8) = (M(f32, v18, 0x8) + 5e+01f);
        M(f32, v18, 0xc) = (M(f32, v18, 0xc) + M(f32, a3, 0x8));
        *(s32 *)v18 = 0;
        v18 = (v18 + 28);
    }
}
