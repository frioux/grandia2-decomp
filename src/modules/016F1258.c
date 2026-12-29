#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlCameraShotPtr[];

void func_016F1258(s32 a0, s32 a1, s32 a2) {
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 pad1C;
    f32 v20[4];
    s32 v30;
    s32 v34;
    f32 v38;
    M(s32, a1, 0x4)++;
    M(s32, a1, 0x18) = (M(s32, a1, 0x18) + 0x666) & 0xffff;
    M(s32, a1, 0x1c) = (M(s32, a1, 0x1c) - 0x444) & 0xffff;
    if (M(s32, a1, 0x4) < 41) {
        M(f32, a1, 0x20) = 2.0f - njSin((M(s32, a1, 0x4) * 0x4000) / 40);
        M(f32, a1, 0x24) = njSin((M(s32, a1, 0x4) * 0x4000) / 40);
    } else
        if (M(s32, a1, 0x4) < 71) {
        M(f32, a1, 0x20) = (M(f32, a1, 0x24) = 1.0f);
    } else
        if (M(s32, a1, 0x4) < 89) {
        M(f32, a1, 0x20) = njCos(((M(s32, a1, 0x4) - 70) * 0x4000) / 50);
        M(f32, a1, 0x24) = 1.0f;
    } else
        if (M(s32, a1, 0x4) < 121) {
        M(f32, a1, 0x20) = njCos(((M(s32, a1, 0x4) - 70) * 0x4000) / 50);
        M(f32, a1, 0x24) = njCos((M(s32, a1, 0x4) - 88) * 0x200);
    } else {
        M(f32, a1, 0x20) = (M(f32, a1, 0x24) = 0.0f);
    }
    if (M(s32, a1, 0x4) < 51) {
        M(f32, a1, 0x28) = (njCos((M(s32, a1, 0x4) * 0x8000) / 50) * (-0.5f)) + 0.5f;
    } else
        if (M(s32, a1, 0x4) < 89) {
        M(f32, a1, 0x28) = 1.0f;
    } else
        if (M(s32, a1, 0x4) < 161) {
        M(f32, a1, 0x28) = (njCos(((M(s32, a1, 0x4) - 88) * 0x8000) / 72) * 0.5f) + 0.5f;
    } else {
        M(s32, a1, 0x28) = 0;
    }
    if (M(s32, a1, 0x4) >= 30) {
        vC = 64;
        v10 = 0;
        v14 = a1 + 140;
        v18 = a1 + 0xc8c;
        while (((u32) v14) < v18) {
            switch (*((s32 *) v14)) {
                case 0:
                    if (!(a2 || (v10 > 0))) {
                    (*((s32 *) v14))++;
                    M(f32, v14, 0x4) = ((((f32) syRand()) / 32768.0f) * 0.5f) + 0.75f;
                    M(s32, v14, 0x8) = 0;
                    M(f32, v14, 0xc) = ((((f32) syRand()) / 32768.0f) * 0.6f) + 0.7f;
                    M(f32, v14, 0x10) = 1.0f / (M(f32, v14, 0xc) * 5e+01f);
                    M(f32, v14, 0x14) = 1.0f;
                    v20[0] = M(f32, a1, 0xc) - M(f32, (*((s32 *) btlCameraShotPtr)), 0x20);
                    *((s32 *) (&v20[1])) = 0;
                    v20[2] = M(f32, a1, 0x14) - M(f32, (*((s32 *) btlCameraShotPtr)), 0x28);
                    njUnitVector((u8 *) v20);
                    v30 = (s32) ((((f32) syRand()) / 32768.0f) * 65536.0f);
                    v38 = (((f32) syRand()) / 32768.0f) * 4e+01f;
                    M(f32, v14, 0x18) = ((M(f32, a1, 0xc) + (njCos(M(s32, a1, 0x18)) * 8e+01f)) + (njCos(v30) * v38)) + ((v20[0] * M(f32, v14, 0x4)) * 0.5f);
                    M(f32, v14, 0x1c) = (M(f32, v14, 0x4) * 45.0f) * 0.5f;
                    M(f32, v14, 0x20) = ((M(f32, a1, 0x14) + (njSin(M(s32, a1, 0x18)) * 8e+01f)) + (njSin(v30) * v38)) + ((v20[2] * M(f32, v14, 0x4)) * 0.5f);
                    *((s32 *) (v14 + 36)) = 0;
                    M(s32, (v14 + 36), 0x4) = 0;
                    M(s32, (v14 + 36), 0x8) = 0;
                    v10 = v10 + 1;
                } else {
                    vC = vC - 1;
                }
                    break;
                case 1:
                    M(f32, v14, 0x8) = M(f32, v14, 0x8) + M(f32, v14, 0x10);
                    M(f32, v14, 0x14) = (M(f32, v14, 0x8) * 0.5f) + 1.0f;
                    if (1.0f <= M(f32, v14, 0x8)) {
                    *((s32 *) v14) = 0;
                }
                    break;
            }
            v14 = v14 + 48;
        }
        if (M(s32, a1, 0x4) == 88) {
            v34 = a0 + 128;
            v30 = ((s32) ((u8 *) (&((struct {
                u8 b[0x254];
            } *) (*((s32 *) btlUnitsPtr)))[M(s32, a1, 0x8)]))) + 128;
            BtlHitResolve(a0, (s32) ((u8 *) (&((struct {
                u8 b[0x254];
            } *) (*((s32 *) btlUnitsPtr)))[M(s32, a1, 0x8)])), (s32) ((((double) atan2f((*((f32 *) v34)) - (*((f32 *) v30)), M(f32, v34, 0x8) - M(f32, v30, 0x8))) * 65536.0) / 6.283184));
            *((s32 *) a1) = 3;
        } else
            if (!vC) {
            *((s32 *) a1) = 0;
        }
    }
}
