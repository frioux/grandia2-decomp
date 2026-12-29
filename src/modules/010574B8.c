#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01057738(s32);
extern s32 func_01057B58(s32);

void func_010574B8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    v4 = ((M(s32, a0, 0x118)) + 48);
    v8 = 0;
    while (v8 < 8) {
        *(s32 *)v4 = 1;
        M(s32, v4, 0x4) = 0;
        vC = ((s32)((((f32)v8) + ((((f32)(syRand())) / 32768.0f) - 0.5f)) * 8192.0f));
        v10 = ((((((f32)(syRand())) / 32768.0f) * 0.5f) + 0.5f) * 9e+02f);
        M(f32, v4, 0x8) = ((njSin(vC) * v10) - 6e+02f);
        M(f32, v4, 0x10) = ((njCos(vC) * v10) + 2e+02f);
        M(f32, v4, 0x14) = (((((f32)(syRand())) / 32768.0f) * 8e+01f) + 7e+01f);
        M(f32, v4, 0x18) = ((((f32)(syRand())) / 32768.0f) * 128.0f);
        v8 = (v8 + 1);
        v4 = (v4 + 28);
    }
    v8 = 0;
    while (v8 < 32) {
        func_01057738(a0);
        func_01057B58(a0);
        v8 = (v8 + 1);
    }
}
