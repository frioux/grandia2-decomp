#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_0100B1A8(s32);
extern s32 func_0100B788(s32);
extern s32 BtlMod100Move64Draw();
extern s32 func_0100D000(s32);
extern s32 func_0100D1C0(s32);
extern s32 func_0100D778(s32);
extern s32 func_0100D998(s32);
extern s32 func_0100E2E0(s32);
extern s32 BtlMod100CameraShot21();
extern s32 BtlMod100CameraShot22();
extern s32 BtlMod100CameraShot23();
extern s32 BtlMod100CameraShot24();
extern s32 BtlMod100CameraShot25();
extern s32 BtlMod100CameraShot26();
extern s32 BtlMod100CameraShot27();

void BtlMod100Move64Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(ActionPartyMoveBegin(a0))) return;
            CameraStart(0, 64, a0, BtlMod100CameraShot21);
            M(s32, a0, 0x118) = BattleAlloc(0x2140);
            v4 = M(s32, a0, 0x118);
            vC = 0;
            while (vC < 10) {
                ((struct { u8 pad[236]; struct { s32 a; u8 p[4]; } e[1]; } *)v4)->e[vC].a = 0;
                vC = (vC + 1);
            }
            M(s32, v4, 0xe4) = 0;
            M(s32, v4, 0x6c) = 0;
            M(s32, v4, 0x78) = 0;
            M(s32, v4, 0x70) = -1;
            v10 = (v4 + 0x13c);
            vC = 0;
            while (vC < 0x100) {
                *(s32 *)v10 = 0;
                vC = (vC + 1);
                v10 = (v10 + 32);
            }
            M(s32, v4, 0x213c) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            func_0100B1A8(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 1, 1.0f);
            } else if (!(M(s32, v4, 0x213c) || (M(s32, a0, 0x28) != M(s32, v8, 0x44)))) {
                SePlayHeld(0x1fa, 0);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x4c) >= 96) {
                M(s32, a0, 0x28) = *(s32 *)v4;
                M(s32, a0, 0x2c) = 0;
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                SePlayHeld(0x1fb, 0);
                func_0100D778(a0);
                M(s32, a0, 0x104) = BtlMod100Move64Draw;
                BtlUnitPartDispSet(a0, M(s32, v8, 0x28), 0);
                CameraStart(0, 48, a0, BtlMod100CameraShot22);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 2:
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, a0, 0x3c) = 0;
            }
            if (M(s32, a0, 0x4c) >= 121) {
                CameraStart(0, 0, a0, BtlMod100CameraShot23);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            CameraStart(0, 64, a0, BtlMod100CameraShot24);
            M(f32, a0, 0x3c) = 0.5f;
            M(s32, a0, 0xa8) = 0;
            M(s32, a0, 0x80) = 0;
            M(f32, a0, 0x88) = -1.8e+02f;
            M(s32, v4, 0x78)++;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                CameraStart(0, 6, a0, BtlMod100CameraShot25);
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, v4, 0x78)++;
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 3:
            if (M(s32, a0, 0x4c) == 16) {
                CameraStart(0, 20, a0, BtlMod100CameraShot26);
            }
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, v4, 0x78)++;
                func_0100D000(a0);
                BtlCamShakeStart(20, 4e+01f, 0.0f, 3e+01f, 0.0f, 0);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 4:
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(a0, 2, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
            } else if (M(s32, a0, 0x4c) == 96) {
                BtlCamShakeStart(90, 0.0f, 5.0f, 0.0f, 5.0f, 0);
            } else if (M(s32, a0, 0x4c) == 144) {
                CameraStart(0, 0x200, a0, BtlMod100CameraShot27);
            } else if (M(s32, a0, 0x4c) == 160) {
                BtlCamShakeStart(30, 4e+01f, 3.0f, 3e+01f, 3.0f, 0);
            } else if (M(s32, a0, 0x4c) == 168) {
                BtlUnitHitAreaTargets(a0, 0);
            } else if (M(s32, a0, 0x4c) >= 0x181) {
                M(s32, v4, 0xe4)++;
                BtlCamShakeStart(96, 3.0f, 0.0f, 3.0f, 0.0f, 0);
                v10 = 4;
                while (v10 < 12) {
                    M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v10]), 0x8) = ((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v10]), 0x8)) | 4);
                    v10 = (v10 + 1);
                }
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 5:
            if (!(M(s32, v4, 0xe4))) {
                CameraStart(1, 64, 0, 0);
                BtlMotionSetTime(a0, (M(f32, a0, 0x44) + 0.5f));
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 6:
            if (BtlMotionEventFind(a0, 3, 0)) {
                BtlUnitPartDispSet(a0, M(s32, v8, 0x28), 1);
                M(s32, v4, 0x78) = 0;
            }
            if (M(s32, a0, 0x4c) < 32) {
                BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                BtlUnitsSetSpeed(a0, 3, 1.0f);
            } else if (M(s32, a0, 0x4c) == 32) {
                BtlUnitsSetSpeed(0, 7, 1.0f);
                M(s32, a0, 0x104) = 0;
            } else if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                M(s32, a0, 0x28) = M(s32, v8, 0x38);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 3:
        if (M(s32, a0, 0x4c) >= 4) {
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v20), 1);
                M(f32, a0, 0x8c) = v20[0];
                M(f32, a0, 0x94) = v20[1];
            }
            BtlChrStartRecovery(a0);
            func_0100B788(a0);
        }
        return;
    }
    func_0100D1C0(a0);
    func_0100D998(a0);
    func_0100E2E0(a0);
}
