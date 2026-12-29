#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01700D30(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    s32 v20;
    f32 v24;
    s32 v28;
    M(s32, a1, 0x12c)++;
    v18 = 0;
    v8 = (a1 + 0x16c);
    vC = (s32)((u8 *)&((struct { u8 pad[0x16c]; struct { u8 b[0x142c]; } e[1]; } *)a1)->e[M(s32, a1, 0x160)]);
    while (((u32)v8 < vC)) {
        switch (M(s32, v8, 0x4)) {
        case 0:
            v18 = (v18 + 1);
            break;
        case 1:
            if (M(s32, v8, 0x8) > 0) {
                M(s32, v8, 0x8)--;
            } else {
                SePlayHeld(0x7a3, (v8 + 16));
                SePlayHeld(0x7a4, (v8 + 16));
                M(s32, v8, 0x24) = EnvLightAlloc((((1 << (*(s32 *)v8)) ^ 0xffff) | 0x10000));
                M(s32, v8, 0x28) = EnvLightAlloc((((1 << (*(s32 *)v8)) ^ 0xffff) | 0x10000));
                EnvLightSetPosition(M(s32, v8, 0x24), (M(f32, v8, 0x10) + (M(f32, v8, 0x1c) * njCos(M(s32, v8, 0xc)))), M(f32, v8, 0x14), (M(f32, v8, 0x18) + (M(f32, v8, 0x1c) * njSin(M(s32, v8, 0xc)))));
                EnvLightSetPosition(M(s32, v8, 0x28), (M(f32, v8, 0x10) + (M(f32, v8, 0x1c) * njCos(((M(s32, v8, 0xc)) + 0x8000)))), M(f32, v8, 0x14), (M(f32, v8, 0x18) + (M(f32, v8, 0x1c) * njSin(((M(s32, v8, 0xc)) + 0x8000)))));
                EnvLightSetIntensity(M(s32, v8, 0x24), 1.0f);
                EnvLightSetIntensity(M(s32, v8, 0x28), 1.0f);
                if (!(M(s32, a1, 0x168))) {
                    EnvLightSetColor(M(s32, v8, 0x24), 1.0f, 0.3f, 1.0f, 0.6f);
                    EnvLightSetColor(M(s32, v8, 0x28), 1.0f, 0.3f, 1.0f, 0.6f);
                } else {
                    EnvLightSetColor(M(s32, v8, 0x24), 1.0f, 0.2f, -0.1f, 1.8f);
                    EnvLightSetColor(M(s32, v8, 0x28), 1.0f, 0.2f, -0.1f, 1.8f);
                }
                EnvLightSetRange(M(s32, v8, 0x24), (M(f32, v8, 0x1c) * 2.0f), (M(f32, v8, 0x1c) * 2.5f));
                EnvLightSetRange(M(s32, v8, 0x28), (M(f32, v8, 0x1c) * 2.0f), (M(f32, v8, 0x1c) * 2.5f));
                M(s32, v8, 0x4) = 2;
            }
            break;
        case 2:
            M(s32, v8, 0xc) = ((M(s32, v8, 0xc)) + 0x444);
            v28 = (((M(s32, v8, 0xc)) + (M(s32, v8, 0xc))) & 0xffff);
            EnvLightSetIntensity(M(s32, v8, 0x24), (((((f32)(syRand())) / 32768.0f) * 0.25f) + 0.75f));
            EnvLightSetIntensity(M(s32, v8, 0x28), (((((f32)(syRand())) / 32768.0f) * 0.25f) + 0.75f));
            EnvLightSetPosition(M(s32, v8, 0x24), (M(f32, v8, 0x10) + (M(f32, v8, 0x1c) * njCos(v28))), M(f32, v8, 0x14), (M(f32, v8, 0x18) + (M(f32, v8, 0x1c) * njSin(v28))));
            EnvLightSetPosition(M(s32, v8, 0x28), (M(f32, v8, 0x10) + (M(f32, v8, 0x1c) * njCos((v28 + 0x8000)))), M(f32, v8, 0x14), (M(f32, v8, 0x18) + (M(f32, v8, 0x1c) * njSin((v28 + 0x8000)))));
            v20 = 0;
            v10 = (v8 + 44);
            v14 = (v8 + 0x142c);
            while (((u32)v10 < v14)) {
                if (0.0f < M(f32, v10, 0x4)) {
                    M(f32, v10, 0x10) = (M(f32, v10, 0x10) + M(f32, v10, 0x18));
                    M(f32, v10, 0x18) = (M(f32, v10, 0x18) - 0.5f);
                    M(s32, v10, 0x1c) = ((M(s32, v10, 0x1c)) + (M(s32, v10, 0x20)));
                    M(f32, v10, 0x4) = (M(f32, v10, 0x4) - 0.020833334f);
                    if (M(f32, v10, 0x10) <= 1e+02f) {
                        M(f32, v10, 0x4) = (M(f32, v10, 0x4) * ((M(f32, v10, 0x10) - 5e+01f) / 5e+01f));
                    }
                } else if (v20 < 2) {
                    if (!(M(s32, a1, 0x168))) {
                        *(s32 *)v10 = ((s32)((((f32)(syRand())) / 32768.0f) * 7.0f));
                    } else {
                        *(s32 *)v10 = 7;
                    }
                    M(f32, v10, 0x4) = 1.0f;
                    M(f32, v10, 0x8) = (((((f32)(syRand())) / 32768.0f) * 0.5f) + 0.75f);
                    v24 = (((((f32)(syRand())) / 32768.0f) * 2.0f) - 1.0f);
                    M(f32, v10, 0x10) = (M(f32, v8, 0x14) + ((M(f32, v8, 0x1c) * njCos(((s32)(v24 * 16384.0f)))) * 0.5f));
                    v24 = (M(f32, v8, 0x1c) * v24);
                    v28 = (((M(s32, v8, 0xc)) + ((s32)((((f32)(syRand())) / 32768.0f) * 16384.0f))) & 0xffff);
                    M(f32, v10, 0xc) = (M(f32, v8, 0x10) + (njCos(v28) * v24));
                    M(f32, v10, 0x14) = (M(f32, v8, 0x18) + (njSin(v28) * v24));
                    M(s32, v10, 0x18) = 0;
                    M(s32, v10, 0x1c) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
                    M(s32, v10, 0x20) = (((s32)((((f32)(syRand())) / 32768.0f) * 16384.0f)) - 0x2000);
                    v20 = (v20 + 1);
                }
                v10 = (v10 + 40);
            }
            if (M(s32, v8, 0x8) < 121) {
                M(s32, v8, 0x8)++;
            } else {
                M(s32, v8, 0x4) = 3;
            }
            break;
        case 3:
            M(f32, v8, 0x20) = (M(f32, v8, 0x20) - 0.033333335f);
            if (M(f32, v8, 0x20) < 0.0f) {
                M(s32, v8, 0x20) = 0;
            }
            M(s32, v8, 0xc) = ((M(s32, v8, 0xc)) + 0x444);
            v28 = (((M(s32, v8, 0xc)) + (M(s32, v8, 0xc))) & 0xffff);
            EnvLightSetIntensity(M(s32, v8, 0x24), M(f32, v8, 0x20));
            EnvLightSetIntensity(M(s32, v8, 0x28), M(f32, v8, 0x20));
            EnvLightSetPosition(M(s32, v8, 0x24), (M(f32, v8, 0x10) + (M(f32, v8, 0x1c) * njCos(v28))), M(f32, v8, 0x14), (M(f32, v8, 0x18) + (M(f32, v8, 0x1c) * njSin(v28))));
            EnvLightSetPosition(M(s32, v8, 0x28), (M(f32, v8, 0x10) + (M(f32, v8, 0x1c) * njCos((v28 + 0x8000)))), M(f32, v8, 0x14), (M(f32, v8, 0x18) + (M(f32, v8, 0x1c) * njSin((v28 + 0x8000)))));
            v1C = 0;
            v10 = (v8 + 44);
            v14 = (v8 + 0x142c);
            while (((u32)v10 < v14)) {
                if (0.0f < M(f32, v10, 0x4)) {
                    M(f32, v10, 0x10) = (M(f32, v10, 0x10) + M(f32, v10, 0x18));
                    M(f32, v10, 0x18) = (M(f32, v10, 0x18) - 0.5f);
                    M(s32, v10, 0x1c) = ((M(s32, v10, 0x1c)) + (M(s32, v10, 0x20)));
                    M(f32, v10, 0x4) = (M(f32, v10, 0x4) - 0.020833334f);
                    if (M(f32, v10, 0x10) <= 1e+02f) {
                        M(f32, v10, 0x4) = (M(f32, v10, 0x4) * ((M(f32, v10, 0x10) - 5e+01f) / 5e+01f));
                    }
                } else {
                    v1C = (v1C + 1);
                }
                v10 = (v10 + 40);
            }
            if (v1C == 128) {
                M(s32, v8, 0x4) = 0;
                EnvLightFree(M(s32, v8, 0x24));
                EnvLightFree(M(s32, v8, 0x28));
            }
            break;
        }
        v8 = (v8 + 0x142c);
    }
    if (v18 == M(s32, a1, 0x160)) {
        CameraStart(1, 96, 0, 0);
        BtlUnitHitAreaTargets(M(s32, a0, 0x18), 0);
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    }
}
