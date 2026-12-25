#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_00108114[];

void func_019F7E00(s32 a0, s32 a1) {
    s32 v8;
    f32 vC;
    switch (M(s32, a1, 0x8)) {
    case 0:
        M(f32, a0, 0x58) = 7.5e+02f;
        M(s32, a0, 0x4c) = 0x4000;
        M(s32, a0, 0x54) = 0x200;
        v8 = (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)(M(s32, a1, 0xc)), 1);
        M(f32, a0, 0x34) = *(f32 *)v8;
        M(f32, a0, 0x38) = 1.5e+02f;
        M(f32, a0, 0x3c) = M(f32, v8, 0x8);
        M(s32, a1, 0x4) = 0x800;
        M(s32, a1, 0x8)++;
    case 1:
        if (M(s32, a1, 0x4) >= 0) {
            vC = (((f32)(M(s32, a1, 0x4))) / 2048.0f);
            vC = (vC * vC);
            M(f32, a0, 0x58) = ((vC * -6e+02f) + 1.35e+03f);
            M(s32, a0, 0x4c) = ((s32)((vC * 4096.0f) + 12288.0f));
            M(s32, a1, 0x4)--;
        }
        M(f32, a0, 0x38) = ((M(f32, M(s32, a1, 0xc), 0x108) * ((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) + 0.5f)) + 1.5e+02f);
        break;
    }
}
