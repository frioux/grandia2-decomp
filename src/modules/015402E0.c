#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];

void func_015402E0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 v1C;
    f32 v20;
    f32 v24;
    f32 v28;
    f32 v2C;
    s32 v30;
    v4 = M(s32, a0, 0x14);
    M(s32, v4, 0x1c) = (((s32)((((f32)(syRand())) / 32768.0f) * 16384.0f)) + 0x6000);
    v14 = 1;
    v10 = 1;
    v14 = (v14 << 12);
    v1C = 0;
    v8 = *(s32 *)btlUnitsPtr;
    vC = (v4 + 40);
    while (((u32)v10 < v14)) {
        if (((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & v10)) {
            *(s32 *)vC = (((s32)((((f32)(syRand())) / 32768.0f) * 1.4e+02f)) + 0x154);
            M(s32, vC, 0x4) = (((s32)((((f32)(syRand())) / 32768.0f) * 1.2e+02f)) + 0x2bc);
            if (!v1C) {
                v20 = v24 = M(f32, v8, 0x80);
                v28 = v2C = M(f32, v8, 0x88);
                v1C = (v1C + 1);
            } else {
                if (M(f32, v8, 0x80) < v20) {
                    v20 = M(f32, v8, 0x80);
                } else if (M(f32, v8, 0x80) > v24) {
                    v24 = M(f32, v8, 0x80);
                }
                if (M(f32, v8, 0x88) < v28) {
                    v28 = M(f32, v8, 0x88);
                } else if (M(f32, v8, 0x88) > v2C) {
                    v2C = M(f32, v8, 0x88);
                }
            }
        }
        v8 = (v8 + 0x254);
        vC = (vC + 8);
        v10 = (v10 + v10);
    }
    M(f32, v4, 0x14) = ((v20 + v24) * 0.5f);
    M(f32, v4, 0x18) = ((v28 + v2C) * 0.5f);
    ((struct { u8 pad[40]; struct { s32 a; u8 p[4]; } e[1]; } *)v4)->e[M(s32, M(s32, a0, 0x18), 0x58)].a = 0x154;
    M(s32, v4, 0xc) = 0;
    M(s32, v4, 0x10) = 0;
    M(s32, v4, 0x20) = *(s32 *)(*(s32 *)btlUnitMaskPtr);
    M(s32, v4, 0x24) = *(s32 *)(*(s32 *)btlUnitMaskPtr);
    M(s32, v4, 0x88) = 0;
    if (*(s32 *)(M(s32, a0, 0x18)) >= 4) {
        M(s32, v4, 0x8c) = *(s32 *)(M(s32, M(s32, a0, 0x18), 0x120));
    } else {
        M(s32, v4, 0x8c) = 0;
    }
    v30 = (v4 + 148);
    *(s32 *)v30 = 0x5e0;
    M(s32, v30, 0x4) = 0;
    M(s32, v30, 0x8) = 35;
    M(s32, v30, 0xc) = 0;
    M(s32, v30, 0x10) = 0;
    v30 = (v30 + 20);
    *(s32 *)v30 = 0x5e1;
    M(s32, v30, 0x4) = -1;
    M(s32, v30, 0x8) = 72;
    M(s32, v30, 0xc) = 0x6aaa;
    M(f32, v30, 0x10) = 4e+02f;
    v30 = (v30 + 20);
    *(s32 *)v30 = 0x5e2;
    M(s32, v30, 0x4) = -1;
    M(s32, v30, 0x8) = 89;
    M(s32, v30, 0xc) = 0xf1c7;
    M(f32, v30, 0x10) = 3e+02f;
    v30 = (v30 + 20);
    *(s32 *)v30 = 0x5e3;
    M(s32, v30, 0x4) = -1;
    M(s32, v30, 0x8) = 108;
    M(s32, v30, 0xc) = 0x8e38;
    M(f32, v30, 0x10) = 6e+02f;
    v30 = (v30 + 20);
    *(s32 *)v30 = 0x5e4;
    M(s32, v30, 0x4) = -1;
    M(s32, v30, 0x8) = 132;
    M(s32, v30, 0xc) = 0;
    M(f32, v30, 0x10) = -1.0f;
}
