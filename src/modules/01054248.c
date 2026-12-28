#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01054248(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    v4 = ((M(s32, a0, 0x118)) + 0x16c);
    v8 = 0;
    while (v8 < 0x100) {
        if (*(s32 *)v4 < -127) break;
        v8 = (v8 + 1);
        v4 = (v4 + 32);
    }
    if (v8 >= 0x100) return;
    v8 = ((M(s32, a0, 0x118)) + 0x140);
    vC = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    v10 = (((((f32)(syRand())) / 32768.0f) * 5e+01f) + 4e+02f);
    M(s32, v4, 0x4) = 0;
    *(s32 *)v4 = 0;
    M(f32, v4, 0x8) = (M(f32, v8, 0x8) + (njSin(vC) * v10));
    M(f32, v4, 0x10) = (M(f32, v8, 0x10) + (njCos(vC) * v10));
    M(f32, v4, 0x14) = (njSin(vC) * 5.0f);
    M(f32, v4, 0x1c) = (njCos(vC) * 5.0f);
    M(f32, v4, 0xc) = 2.5e+02f;
    M(f32, v4, 0x18) = 4.0f;
}
