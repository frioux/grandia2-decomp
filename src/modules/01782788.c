#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01782788(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    v8 = M(s32, a0, 0x14);
    vC = (v8 + 172);
    v10 = 0;
    while (v10 < 8) {
        if (*(s32 *)vC <= 0) break;
        v10 = (v10 + 1);
        vC = (vC + 44);
    }
    if (v10 >= 8) return;
    *(s32 *)vC = 1;
    M(s32, vC, 0x4) = 0;
    M(s32, vC, 0x8) = 0;
    M(f32, vC, 0x18) = 45.0f;
    M(f32, vC, 0x1c) = 5e+01f;
    M(f32, vC, 0xc) = *(f32 *)a1;
    M(f32, vC, 0x10) = M(f32, a1, 0x4);
    M(f32, vC, 0x14) = M(f32, a1, 0x8);
    M(s32, vC, 0x20) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    M(s32, vC, 0x24) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    M(s32, vC, 0x28) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    if (((((f32)(syRand())) / 32768.0f) < 0.33f)) {
        SePlayEx(0x7cd, 8, (((M(s32, vC, 0x24)) >> 8) & 255), 0);
    } else if (((((f32)(syRand())) / 32768.0f) < 0.5f)) {
        SePlayEx(0x7ce, 8, (((M(s32, vC, 0x24)) >> 8) & 255), 0);
    } else {
        SePlayEx(0x7cf, 8, (((M(s32, vC, 0x24)) >> 8) & 255), 0);
    }
}
