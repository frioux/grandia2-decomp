#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_018794D8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    v4 = ((M(s32, a0, 0x118)) + 0x1e8);
    v8 = 0;
    while (v8 < 32) {
        vC = ((s32)(((f32)((v8 / 8) * 0x4000)) + ((((f32)(syRand())) / 32768.0f) * 14336.0f)));
        v10 = (((((f32)(syRand())) / 32768.0f) * 1e+02f) + 5e+02f);
        M(s32, v4, 0x4) = ((s32)((((f32)(syRand())) / 32768.0f) * -16.0f));
        *(s32 *)v4 = ((M(s32, v4, 0x4)) / 4);
        M(f32, v4, 0x8) = (M(f32, a0, 0x80) + (njSin(vC) * v10));
        M(f32, v4, 0x10) = (M(f32, a0, 0x88) + (njCos(vC) * v10));
        M(f32, v4, 0x14) = (njSin(vC) * 1e+01f);
        M(f32, v4, 0x1c) = (njCos(vC) * 1e+01f);
        M(f32, v4, 0xc) = 1.2e+02f;
        M(s32, v4, 0x18) = 0;
        v8 = (v8 + 1);
        v4 = (v4 + 32);
    }
}
