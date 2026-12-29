#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern s32 BtlMod187MovePay(s32);
extern s32 BtlMod187MoveRelease(s32);
extern s32 BtlMod187MoveFinish(s32);
extern s32 func_01877D70(s32);
extern s32 func_018781F0(s32);
extern s32 BtlMod187Unit4Attack3Draw();
extern s32 func_01879128(s32);
extern s32 func_018791A0(s32);
extern s32 func_01879260(s32);
extern s32 func_018793E8(s32);
extern s32 func_018794D8(s32);
extern s32 func_01879748(s32);
extern s32 FxMod187Spawn(s32);
extern s32 func_01879E88(s32);
extern s32 BtlMod187CameraShot2();
extern s32 BtlMod187CameraShot3();

void func_01878338(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    v8 = M(s32, a0, 0x118);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlMod187MovePay(a0))) return;
            CameraStart(0, 64, a0, BtlMod187CameraShot2);
            M(s32, a0, 0x118) = BattleAlloc(0x15ec);
            v8 = M(s32, a0, 0x118);
            M(s32, v8, 0x1a4) = 0;
            M(s32, v8, 0xc) = 0;
            M(s32, v8, 0x14) = 0;
            vC = 0;
            while (vC < 2) {
                ((struct { u8 pad[0x1b8]; struct { s32 a; u8 p[20]; } e[1]; } *)v8)->e[vC].a = 0;
                vC = (vC + 1);
            }
            vC = 0;
            while (vC < 32) {
                ((struct { u8 pad[0x1e8]; struct { s32 a; u8 p[28]; } e[1]; } *)v8)->e[vC].a = -0x100;
                vC = (vC + 1);
            }
            vC = (v8 + 0x5e8);
            v10 = 0;
            while (v10 < 64) {
                *(s32 *)vC = 0;
                v10 = (v10 + 1);
                vC = (vC + 64);
            }
            M(s32, a0, 0x4c) = 0;
            M(s32, v8, 0x15e8) = 1;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTargetAt(a0, 32, 0x100);
            func_01877D70(a0);
            if (!(M(s32, v8, 0x15e8))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = *(s32 *)v8;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, a0, 0x3c) = 0;
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) >= 151) {
                M(f32, a0, 0x3c) = 0.5f;
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            if (BtlMotionEventFind(a0, 3, 0)) {
                func_01879128(a0);
                func_018794D8(a0);
                M(s32, a0, 0x104) = BtlMod187Unit4Attack3Draw;
                CameraStart(0, 32, a0, BtlMod187CameraShot3);
                BtlCamShakeStart(20, 1e+02f, 0.0f, 5e+01f, 0.0f, 0);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 4:
            if (M(s32, a0, 0x4c) < 8) {
                v10 = 0;
                while (v10 < 8) {
                    FxMod187Spawn(a0);
                    v10 = (v10 + 1);
                }
            }
            if (BtlMotionEventFind(a0, 3, 0)) {
                func_01879260(a0);
                BtlCamShakeStart(10, 8e+01f, 3e+01f, 3e+01f, 3e+01f, 0);
                BtlUnitHitAreaTargets(a0, 0);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 5:
            if (M(s32, a0, 0x4c) == 40) {
                BtlCamShakeStart(50, 3e+01f, 0.0f, 3e+01f, 0.0f, 0);
            } else if (M(s32, a0, 0x4c) >= 128) {
                v10 = M(s32, a0, 0x120);
                M(s32, a0, 0x28) = M(s32, v10, 0x28);
                M(s32, a0, 0x2c) = M(s32, v10, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v10, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                CameraStart(1, 64, 0, 0);
                M(s32, a0, 0x104) = 0;
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        if (M(s32, a0, 0x4c) >= 4) {
            v10 = M(s32, a0, 0x120);
            M(s32, a0, 0xc0) = 1;
            M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v10)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
            BtlMod187MoveFinish(a0);
            BtlMod187MoveRelease(a0);
            func_018781F0(a0);
        }
        return;
    }
    func_018791A0(a0);
    func_018793E8(a0);
    func_01879748(a0);
    func_01879E88(a0);
}
