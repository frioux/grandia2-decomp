#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01621DB0(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
    s32 pad18;
    s32 pad1C;
    u8 v20[0x40];
    f32 v60[4];
    v8 = (a1 + 52);
    v10 = ((s32)((((f32)syRand()) / 32768.0f) * 65535.0f));
    v14 = (M(f32, v8, 0x9c) * (((f32)syRand()) / 32768.0f));
    vC = (M(s32, v8, 0xc4) + (s32)(((((f32)syRand()) / 32768.0f) < 0.5f ? M(s32, v8, 0xc8) : -M(s32, v8, 0xc8)) * (((f32)syRand()) / 32768.0f)));
    *(s32 *)a0 = 0;
    M(s32, a0, 0x4) = ((s32)(((f32)vC) * M(f32, v8, 0xcc)));
    M(s32, a0, 0x8) = ((s32)(((f32)vC) * M(f32, v8, 0xd0)));
    M(s32, a0, 0xc) = ((s32)(((f32)vC) * M(f32, v8, 0xd4)));
    M(f32, a0, 0x10) = (M(f32, v8, 0xb0) + ((M(f32, v8, 0xb0) * ((((f32)syRand()) / 32768.0f) < 0.5f ? M(f32, v8, 0xb4) : (-(M(f32, v8, 0xb4))))) * (((f32)syRand()) / 32768.0f)));
    M(f32, a0, 0x14) = ((M(f32, M(s32, a1, 0x114), 0x80) + (njCos(M(s32, a1, 0x1b8)) * M(f32, v8, 0x90))) + (njCos(v10) * v14));
    M(f32, a0, 0x18) = (M(f32, a0, 0x10) * 0.5f);
    M(f32, a0, 0x1c) = ((M(f32, M(s32, a1, 0x114), 0x88) + (njSin(M(s32, a1, 0x1b8)) * M(f32, v8, 0x90))) + (njSin(v10) * v14));
    if ((((f32)syRand()) / 32768.0f) < 0.5f) {
        *(s32 *)&v60[0] = 0;
        v60[1] = (M(f32, v8, 0xb8) + ((M(f32, v8, 0xb8) * ((((f32)syRand()) / 32768.0f) < 0.5f ? M(f32, v8, 0xbc) : (-(M(f32, v8, 0xbc))))) * (((f32)syRand()) / 32768.0f)));
        *(s32 *)&v60[2] = 0;
        njUnitMatrix(((u8 *)v20));
        njRotateXYZ(((u8 *)v20), ((s32)((((f32)syRand()) / 32768.0f) * ((f32)(M(s32, v8, 0xc0))))), ((s32)((((f32)syRand()) / 32768.0f) * 65535.0f)), 0);
        njCalcVector(((u8 *)v20), ((u8 *)v60), (a0 + 32));
    } else {
        M(s32, a0, 0x20) = 0;
        M(s32, a0, 0x24) = 0;
        M(s32, a0, 0x28) = 0;
    }
}
