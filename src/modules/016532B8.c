#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_016532B8(s32 a0, s32 a1) {
    s32 pad8;
    s32 padC;
    f32 v10[4];
    u8 v20[0x10];
    u8 v30[0x40];
    s32 v70;
    *(f32 *)a0 = M(f32, a0, 0xc) = (((M(f32, a0, 0x68) + M(f32, a0, 0x74)) + M(f32, a0, 0x80)) / 3.0f);
    M(f32, a0, 0x4) = M(f32, a0, 0x10) = (((M(f32, a0, 0x6c) + M(f32, a0, 0x78)) + M(f32, a0, 0x84)) / 3.0f);
    M(f32, a0, 0x8) = M(f32, a0, 0x14) = (((M(f32, a0, 0x70) + M(f32, a0, 0x7c)) + M(f32, a0, 0x88)) / 3.0f);
    njUnitVector((a0 + 12));
    M(f32, a0, 0x68) = (M(f32, a0, 0x68) - *(f32 *)a0);
    M(f32, a0, 0x6c) = (M(f32, a0, 0x6c) - M(f32, a0, 0x4));
    M(f32, a0, 0x70) = (M(f32, a0, 0x70) - M(f32, a0, 0x8));
    M(f32, a0, 0x74) = (M(f32, a0, 0x74) - *(f32 *)a0);
    M(f32, a0, 0x78) = (M(f32, a0, 0x78) - M(f32, a0, 0x4));
    M(f32, a0, 0x7c) = (M(f32, a0, 0x7c) - M(f32, a0, 0x8));
    M(f32, a0, 0x80) = (M(f32, a0, 0x80) - *(f32 *)a0);
    M(f32, a0, 0x84) = (M(f32, a0, 0x84) - M(f32, a0, 0x4));
    M(f32, a0, 0x88) = (M(f32, a0, 0x88) - M(f32, a0, 0x8));
    M(f32, a0, 0x18) = (M(f32, a1, 0x80) + ((M(f32, a1, 0x80) * ((((f32)syRand()) / 32768.0f) < 0.5f ? M(f32, a1, 0x84) : (-(M(f32, a1, 0x84))))) * (((f32)syRand()) / 32768.0f)));
    v70 = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
    v10[0] = njCos(v70);
    *(s32 *)&v10[1] = 0;
    v10[2] = njSin(v70);
    njUnitMatrix(((u8 *)v30));
    njRotateXYZ(((u8 *)v30), ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f)), ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f)), ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f)));
    njCalcVector(((u8 *)v30), ((u8 *)v10), ((u8 *)v20));
    njUnitMatrix((a0 + 28));
    v70 = ((s32)((((f32)syRand()) / 32768.0f) * 1024.0f));
    njRotate((a0 + 28), ((u8 *)v20), v70);
}
