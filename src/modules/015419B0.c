#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_00108214[];

void func_015419B0(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
    v8 = M(s32, a1, 0x10);
    vC = M(s32, v8, 0x14);
    switch (M(s32, a1, 0x8)) {
    case 0:
        v10 = ((M(s32, a1, 0xc)) + 128);
        if (M(s32, vC, 0x8c) != 184) {
            M(f32, a0, 0x58) = 3.2e+02f;
            M(f32, a0, 0x34) = *(f32 *)v10;
            M(f32, a0, 0x38) = 1.4e+02f;
            M(f32, a0, 0x3c) = M(f32, v10, 0x8);
            M(s32, a0, 0x4c) = 0x3e00;
            M(s32, a0, 0x50) = (((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x8000) & 0xffff);
            M(s32, a0, 0x54) = 0;
            switch (M(s32, vC, 0x8c)) {
            case 162:
                M(f32, a0, 0x38) = 2.7e+02f;
                M(s32, a0, 0x50) = (((M(s32, a0, 0x50)) + 0x4000) & 0xffff);
                break;
            case 163:
                M(f32, a0, 0x38) = 2.7e+02f;
                M(s32, a0, 0x50) = (((M(s32, a0, 0x50)) - 0x4000) & 0xffff);
                break;
            case 161:
                M(f32, a0, 0x58) = 4.2e+02f;
                M(f32, a0, 0x38) = 2.7e+02f;
                break;
            }
        }
        M(s32, a1, 0x8)++;
        break;
    case 1:
        M(s32, a1, 0x4) = 0;
        break;
    case 2:
        (*(s32 (**)(s32, f32, f32, f32, f32, s32))D_00108214)(120, 0.0f, 1.0f, 0.0f, 0.0f, 1);
        M(s32, a1, 0x8)++;
    case 3:
        v14 = (M(s32, a1, 0x4) < 31 ? (((*(f32 (**)(s32))D_00100598)((((M(s32, a1, 0x4)) * 0x8000) / 30)) * -0.5f) + 0.5f) : 1.0f);
        M(f32, a0, 0x58) = (M(f32, a0, 0x58) + (v14 * 0.41666666f));
        break;
    }
    M(s32, a1, 0x4)++;
}
