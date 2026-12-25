#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_00101970[];
extern u8 D_00108114[];

void func_014827A8(s32 a0, s32 a1) {
    s32 v8;
    f32 vC;
    M(s32, a1, 0x4)++;
    switch (M(s32, a1, 0x8)) {
    case 0:
        v8 = M(s32, a1, 0xc);
        M(f32, a0, 0x58) = 8e+02f;
        M(f32, a0, 0x34) = M(f32, v8, 0x80);
        M(f32, a0, 0x38) = M(f32, (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)v8, 1), 0x4);
        M(f32, a0, 0x3c) = M(f32, v8, 0x88);
        M(s32, a0, 0x4c) = 0x2000;
        M(s32, a0, 0x50) = (((s32)((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 16384.0f)) + 0x6000);
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x4) = 0;
        M(s32, a1, 0x8)++;
        break;
    case 1:
        M(s32, a1, 0x4) = 0;
        break;
    case 2:
        if (M(s32, a1, 0x4) < 31) {
            vC = (1.0f - (((*(f32 (**)(s32))D_00100598)((((M(s32, a1, 0x4)) * 0x8000) / 30)) * 0.5f) + 0.5f));
            M(f32, a0, 0x58) = ((vC * 8e+02f) + 8e+02f);
        }
        break;
    }
}
