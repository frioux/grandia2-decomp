#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern s32 func_01088918(s32);
extern s32 func_01088D38(s32);
extern s32 BtlMod108Move100Draw();
extern s32 func_01089B00(s32);
extern s32 func_01089D80(s32);
extern s32 func_0108A1A0(s32);
extern s32 BtlMod108CameraShot9();
extern s32 BtlMod108CameraShot10();

void BtlMod108Move100Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(ActionPartyMoveBegin(a0))) return;
            M(s32, a0, 0x118) = BattleAlloc(0xf14);
            v4 = M(s32, a0, 0x118);
            vC = 0;
            while (vC < 8) {
                ((struct { u8 pad[48]; struct { s32 a; u8 p[24]; } e[1]; } *)v4)->e[vC].a = 0;
                vC = (vC + 1);
            }
            vC = 0;
            while (vC < 128) {
                ((struct { u8 pad[0x110]; struct { s32 a; u8 p[24]; } e[1]; } *)v4)->e[vC].a = 0;
                vC = (vC + 1);
            }
            M(f32, v4, 0x2c) = 1.0f;
            M(s32, v4, 0xf10) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_01088918(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (!(M(s32, v4, 0xf10) || (M(s32, a0, 0x28) != M(s32, v8, 0x44)))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                CameraStart(0, 0, a0, BtlMod108CameraShot9);
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            SePlayHeld(0x3a6, 0);
            SePlayHeld(0x985, 0);
            BtlUnitsSetSpeed(0, 7, 0.0f);
            BtlUnitsSetSpeed(a0, 1, 1.0f);
            M(s32, a0, 0x24) = M(s32, v4, 0x20);
            M(s32, a0, 0x20) = M(s32, v4, 0x24);
            M(s32, a0, 0x28) = M(s32, v4, 0x28);
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = 0;
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0xa8) = 0;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) == 180) {
                SePlayHeld(0x986, 0);
            }
            break;
        case 2:
            M(s32, a0, 0x104) = BtlMod108Move100Draw;
            CameraStart(8, 0, a0, 0);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 3:
            if (M(s32, a0, 0x4c) == 1) {
                SePlayHeld(0x987, 0);
                SePlayHeld(0x988, 0);
                func_01089B00(a0);
                CameraStart(0, 0, a0, BtlMod108CameraShot10);
                BtlUnitsSetSpeed(a0, 2, 1.0f);
                M(s32, a0, 0x24) = (v8 + 32);
                M(s32, a0, 0x20) = M(s32, v8, 0x8);
                M(s32, a0, 0x28) = M(s32, v4, 0x4);
                M(s32, a0, 0x2c) = 0;
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x8);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
                BtlMotionSetTime(a0, (BtlMotionKeyTime(a0, 3, 0) + 0.5f));
            } else if (M(s32, a0, 0x4c) == 128) {
                BtlUnitHitAreaTargets(a0, 0);
            } else if (M(s32, a0, 0x4c) >= 160) {
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 4:
            if (M(s32, a0, 0x4c) < 96) {
                M(f32, v4, 0x2c) = (M(f32, v4, 0x2c) - 0.010416667f);
                if (M(s32, a0, 0x4c) >= 65) {
                    BtlUnitsSetSpeed(0, 7, (((f32)((M(s32, a0, 0x4c)) - 64)) / 32.0f));
                    BtlUnitsSetSpeed(a0, 3, 1.0f);
                }
            } else {
                M(s32, a0, 0x104) = 0;
                BtlUnitsSetSpeed(0, 7, 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 2:
        if (M(s32, a0, 0x4c) >= 4) {
            CameraStart(1, 64, 0, 0);
            M(s32, a0, 0x28) = M(s32, v8, 0x38);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(Block12, a0, 140) = M(Block12, a0, 128);
            BtlChrStartRecovery(a0);
            func_01088D38(a0);
        }
        return;
    }
    func_01089D80(a0);
    func_0108A1A0(a0);
}
