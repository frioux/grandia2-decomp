#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_00100A44[];
extern u8 D_0010190C[];

void func_01493EE0(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    v8 = M(s32, a1, 0x10);
    switch (M(s32, a1, 0x8)) {
    case 0:
        *(s32 *)a1 = ((*(s32 *)a1) | 0x1000);
        vC = ((M(s32, a1, 0xc)) + 128);
        M(f32, a0, 0x58) = 1.6e+03f;
        M(s32, a0, 0x4c) = 0x3500;
        if (((*(f32 *)vC == 0.0f) && (M(f32, vC, 0x8) == 0.0f))) {
            M(s32, a0, 0x50) = 0x8000;
        } else {
            M(s32, a0, 0x50) = ((s32)((((double)((*(f32 (**)(f32, f32))D_0010190C)(*(f32 *)vC, M(f32, vC, 0x8)))) * 65536.0) / 6.283184));
        }
        M(f32, a0, 0x40) = (*(f32 *)vC - ((*(f32 (**)(s32))D_00100A44)(M(s32, a0, 0x50)) * M(f32, a0, 0x58)));
        M(f32, a0, 0x44) = 384.0f;
        M(f32, a0, 0x48) = (M(f32, vC, 0x8) - ((*(f32 (**)(s32))D_00100598)(M(s32, a0, 0x50)) * M(f32, a0, 0x58)));
        v10 = (((M(s32, v8, 0x20)) - (M(s32, a0, 0x50))) & 0xffff);
        if (0x7fff >= v10) {
            M(s32, a0, 0x50) = ((M(s32, a0, 0x50)) + 0xd00);
            M(s32, a0, 0x54) = 0x400;
            if (v10 < 0x4000) {
                M(f32, a0, 0x44) = (M(f32, a0, 0x44) + 384.0f);
            }
        } else {
            M(s32, a0, 0x50) = ((M(s32, a0, 0x50)) - 0xd00);
            M(s32, a0, 0x54) = 0xfc00;
            if (0xbfff < v10) {
                M(f32, a0, 0x44) = (M(f32, a0, 0x44) + 384.0f);
            }
        }
        M(s32, a1, 0x8)++;
    case 1:
        break;
    }
}
