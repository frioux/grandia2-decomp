#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlCameraShotPtr[];
extern s32 func_014903A0(s32, s32);
extern s32 func_014908F8(s32);
extern s32 func_01491AA8();
extern s32 FxMod149Spawn(s32);
extern s32 func_01492358(s32);
extern s32 FxMod149Spawn2(s32, s32, s32, f32);
extern s32 func_014929E8(s32);
extern s32 func_01492EA8(s32);
extern s32 FxMod149Spawn4(s32, s32);
extern s32 func_014935B8(s32);
extern s32 func_014938E8(s32, s32);
extern s32 BtlMod149CameraShot();
extern s32 BtlMod149CameraShot2();

void FxMod149Update(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        CameraStart(0, 64, v8, BtlMod149CameraShot);
        M(s32, v4, 0x28) = 0;
        vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v8, 0x58)]);
        M(s32, v4, 0x20) = ((s32)((((double)(atan2f((M(f32, vC, 0x80) - M(f32, v8, 0x80)), (M(f32, vC, 0x88) - M(f32, v8, 0x88))))) * 65536.0) / 6.283184));
        M(s32, v4, 0x1c) = 0;
        M(f32, v4, 0x4) = (M(f32, v8, 0x80) + (njSin(M(s32, v4, 0x20)) * 1.5e+02f));
        M(s32, v4, 0x8) = 0;
        M(f32, v4, 0xc) = (M(f32, v8, 0x88) + (njCos(M(s32, v4, 0x20)) * 1.5e+02f));
        M(f32, v4, 0x10) = M(f32, v8, 0x80);
        M(s32, v4, 0x14) = 0;
        M(f32, v4, 0x18) = M(f32, v8, 0x88);
        M(f32, v4, 0x24) = 15.0f;
        M(s32, v4, 0x2c) = 0;
        M(f32, v4, 0x30) = 1.0f;
        M(s32, v4, 0x34) = 0;
        M(s32, v4, 0x38) = 0;
        M(s32, v4, 0x3c) = 0;
        v10 = (v4 + 0x1ec);
        vC = 0;
        while (vC < 4) {
            M(f32, v10, 0x4) = -512.0f;
            vC = (vC + 1);
            v10 = (v10 + 12);
        }
        *(s32 *)v4 = 1;
        M(s32, a0, 0x8)++;
    case 1:
        func_014903A0(a0, v4);
        if (!(*(s32 *)v4)) {
            M(s32, a0, 0x24) = func_01491AA8;
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
            SePlayHeld(0x597, (v4 + 4));
            SePlayHeld(0x598, (v4 + 4));
        }
        break;
    case 2:
        if (M(s32, a0, 0xc) >= 65) {
            M(f32, v4, 0x28) = (M(f32, v4, 0x28) + 0.015625f);
            if (1.0f <= M(f32, v4, 0x28)) {
                SePlayHeld(0x596, (v4 + 4));
                SePlayHeld(0x599, (v4 + 4));
                M(f32, v4, 0x28) = M(f32, v4, 0x2c) = 1.0f;
                M(s32, M(s32, a0, 0x18), 0x50)++;
                M(s32, M(s32, a0, 0x18), 0x54) = 0;
                M(s32, a0, 0x8)++;
            } else {
                M(f32, v4, 0x2c) = powf(M(f32, v4, 0x28), 4.0f);
            }
            if (!((M(s32, a0, 0xc)) & 3)) {
                v14 = M(f32, v4, 0x28);
                while (0.0f < v14) {
                    FxMod149Spawn2(v4, (v4 + 4), ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)), (((((f32)(syRand())) / 32768.0f) * 8.0f) + 16.0f));
                    v14 = (v14 - 0.125f);
                }
            }
        }
        break;
    case 3:
        break;
    case 4:
        M(s32, *(s32 *)btlCameraShotPtr, 0x10) = v4;
        CameraStart(0, 0, v8, BtlMod149CameraShot2);
        M(s32, a0, 0xc) = 0;
        SePlayHeld(0x59a, (v4 + 4));
        SePlayHeld(0x5ad, (v4 + 4));
        M(s32, a0, 0x8)++;
    case 5:
    case 6:
        if (M(s32, a0, 0xc) < 16) {
            M(f32, v4, 0x34) = (M(f32, v4, 0x34) + 0.0625f);
            M(s32, v4, 0x1c) = ((M(s32, v4, 0x1c)) - 0x100);
        }
        if (M(s32, a0, 0xc) >= 12) {
            M(f32, v4, 0x4) = (M(f32, v4, 0x4) + (njSin(M(s32, v4, 0x20)) * M(f32, v4, 0x24)));
            M(f32, v4, 0xc) = (M(f32, v4, 0xc) + (njCos(M(s32, v4, 0x20)) * M(f32, v4, 0x24)));
            if (M(s32, a0, 0x8) == 5) {
                if (1e+03f < njSqrt(((M(f32, v4, 0x4) * M(f32, v4, 0x4)) + (M(f32, v4, 0xc) * M(f32, v4, 0xc))))) {
                    M(s32, M(s32, a0, 0x18), 0x50)++;
                    M(s32, M(s32, a0, 0x18), 0x54) = 0;
                    M(s32, a0, 0x8)++;
                }
            } else {
                M(f32, v4, 0x2c) = (M(f32, v4, 0x2c) + 0.03125f);
                M(f32, v4, 0x28) = ((2.0f - M(f32, v4, 0x2c)) / M(f32, v4, 0x2c));
                M(f32, v4, 0x30) = M(f32, v4, 0x2c);
                if (2.0f <= M(f32, v4, 0x2c)) {
                    CameraStart(1, 64, 0, 0);
                    M(s32, v4, 0x28) = 0;
                    M(s32, a0, 0x8)++;
                    M(s32, a0, 0xc) = 0;
                }
            }
            if ((((M(s32, a0, 0xc)) & 15) == 15)) {
                ((struct { u8 pad[0x1ec]; struct { f32 a; u8 p[8]; } e[1]; } *)v4)->e[M(s32, v4, 0x38)].a = M(f32, v4, 0x4);
                ((struct { u8 pad[0x1f0]; struct { s32 a; u8 p[8]; } e[1]; } *)v4)->e[M(s32, v4, 0x38)].a = 0;
                ((struct { u8 pad[0x1f4]; struct { f32 a; u8 p[8]; } e[1]; } *)v4)->e[M(s32, v4, 0x38)].a = M(f32, v4, 0xc);
                M(s32, v4, 0x38)++;
                if (M(s32, v4, 0x38) >= 4) {
                    M(s32, v4, 0x38) = 0;
                }
            }
            vC = (v4 + 0x1ec);
            v10 = 0;
            while (v10 < 4) {
                M(f32, vC, 0x4) = (M(f32, vC, 0x4) - 5.0f);
                v10 = (v10 + 1);
                vC = (vC + 12);
            }
        }
        break;
    case 7:
        if (M(s32, a0, 0xc) >= 92) {
            M(s32, a0, 0x24) = 0;
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
        }
        break;
    case 8:
        if (M(s32, a0, 0xc) >= 4) {
            *(s32 *)a0 = 0;
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            func_014908F8(v4);
            BattleFree(M(s32, a0, 0x14));
        }
        return;
    }
    if (0.0f < M(f32, v4, 0x28)) {
        ModelTreeScrollUv(M(s32, v4, 0x40), -8, -16);
        ModelTreeScrollUv(M(s32, v4, 0x48), -16, -8);
    }
    if (M(s32, a0, 0x8) < 7) {
        if (!(!((M(s32, a0, 0xc)) & 1) || (M(s32, a0, 0x8) < 2))) {
            FxMod149Spawn(v4);
        }
        if (!(((M(s32, a0, 0xc)) & 3) || (M(s32, a0, 0x8) < 3))) {
            FxMod149Spawn2(v4, (v4 + 4), ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)), (((((f32)(syRand())) / 32768.0f) * 8.0f) + 16.0f));
            FxMod149Spawn2(v4, (v4 + 4), ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)), (((((f32)(syRand())) / 32768.0f) * 8.0f) + 16.0f));
            FxMod149Spawn2(v4, (v4 + 4), ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)), (((((f32)(syRand())) / 32768.0f) * 8.0f) + 16.0f));
            FxMod149Spawn2(v4, (v4 + 4), ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)), (((((f32)(syRand())) / 32768.0f) * 8.0f) + 16.0f));
            FxMod149Spawn2(v4, (v4 + 4), ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)), (((((f32)(syRand())) / 32768.0f) * 8.0f) + 16.0f));
            FxMod149Spawn2(v4, (v4 + 4), ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)), (((((f32)(syRand())) / 32768.0f) * 8.0f) + 16.0f));
            FxMod149Spawn2(v4, (v4 + 4), ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)), (((((f32)(syRand())) / 32768.0f) * 8.0f) + 16.0f));
            FxMod149Spawn2(v4, (v4 + 4), ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)), (((((f32)(syRand())) / 32768.0f) * 8.0f) + 16.0f));
        }
        if (!(!((M(s32, a0, 0xc)) & 1) || (M(s32, a0, 0x8) < 3))) {
            FxMod149Spawn4(v4, (v4 + 4));
        }
    }
    if (M(s32, a0, 0x8) >= 5) {
        func_014938E8(v4, a0);
    }
    func_01492358(v4);
    func_014929E8(v4);
    func_01492EA8(v4);
    func_014935B8(v4);
}
