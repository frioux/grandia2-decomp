#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_00101970[];

void func_01662F68(s32 a0, s32 a1) {
    s32 v8;
    switch (M(s32, a1, 0x8)) {
    case 0:
        v8 = ((M(s32, a1, 0xc)) + 128);
        M(f32, a0, 0x58) = 7.2e+02f;
        M(f32, a0, 0x34) = *(f32 *)v8;
        M(f32, a0, 0x38) = 2e+02f;
        M(f32, a0, 0x3c) = M(f32, v8, 0x8);
        M(s32, a0, 0x4c) = 0x3000;
        M(s32, a0, 0x50) = (((s32)((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 16384.0f)) + 0x6000);
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
        break;
    case 1:
        break;
    case 2:
        M(s32, a1, 0x4) = 0;
        M(s32, a1, 0x8)++;
    case 3:
        if (M(s32, a1, 0x4) < 253) {
            M(f32, a0, 0x58) = (((((*(f32 (**)(s32))D_00100598)((((M(s32, a1, 0x4)) * 0x8000) / 252)) * 0.5f) + 0.5f) * 8e+01f) + 6.4e+02f);
            if (M(s32, a1, 0x4) == 252) {
                M(s32, a1, 0x8)++;
            }
        }
        break;
    }
    M(s32, a1, 0x4)++;
}
