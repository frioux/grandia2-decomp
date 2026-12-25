#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01641C50(s32 a0) {
    *(f32 *)a0 = 7e+01f;
    M(f32, a0, 0x4) = 4.0f;
    M(f32, a0, 0x8) = 0.5f;
    M(f32, a0, 0xc) = 3.0f;
    M(f32, a0, 0x10) = 0.5f;
    M(f32, a0, 0x14) = 2.0f;
    M(s32, a0, 0x18) = 0;
    M(s32, a0, 0x1c) = 0x1555;
    M(s32, a0, 0x20) = 0;
    M(s32, a0, 0x24) = 40;
    M(s32, a0, 0x28) = 80;
    M(s32, a0, 0x2c) = 120;
    M(s32, a0, 0x30) = 0;
    M(s32, a0, 0x34) = 60;
    M(f32, a0, 0x38) = 4e+02f;
    M(s32, a0, 0x3c) = 16;
    M(s32, a0, 0x40) = 66;
    M(s32, a0, 0x44) = 150;
    M(s32, a0, 0x48) = 0;
    M(s32, a0, 0x4c) = 60;
    M(s32, a0, 0x50) = 150;
}
