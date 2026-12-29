#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlFlareStrengthPtr[];
extern u8 gSpecialBattlePtr[];
extern u8 fxStatusIconAlphaPtr[];
extern s32 func_01006380(s32);
extern s32 func_01006988(s32);
extern s32 BtlMod100Move63Draw();
extern s32 func_010091C0(s32);
extern s32 func_010092E8(s32);
extern s32 func_010093F0(s32);
extern s32 func_01009DE0(s32);
extern s32 func_01009EC0(s32);
extern s32 BtlMod100CameraShot10();
extern s32 BtlMod100CameraShot11();
extern s32 BtlMod100CameraShot12();
extern s32 BtlMod100CameraShot13();
extern s32 BtlMod100CameraShot14();
extern s32 BtlMod100CameraShot15();
extern s32 BtlMod100CameraShot16();
extern s32 BtlMod100CameraShot17();
extern s32 BtlMod100CameraShot18();
extern s32 BtlMod100CameraShot19();
extern s32 BtlMod100CameraShot20();

void BtlMod100Move63Proc(s32 a0) {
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
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(ActionPartyMoveBegin(a0))) return;
            M(s32, a0, 0x118) = BattleAlloc(0x170);
            CameraStart(0, 64, a0, BtlMod100CameraShot10);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x58) = 0;
            v10 = 0;
            while (v10 < 4) {
                ((struct { u8 pad[108]; struct { s32 a; u8 p[20]; } e[1]; } *)v4)->e[v10].a = 0;
                v10 = (v10 + 1);
            }
            v10 = 0;
            while (v10 < 8) {
                ((struct { u8 pad[204]; struct { s32 a; u8 p[16]; } e[1]; } *)v4)->e[v10].a = 0;
                v10 = (v10 + 1);
            }
            M(s32, v4, 0x5c) = 0;
            M(s32, v4, 0x44) = 0;
            if (((((*(s32 *)(*(s32 *)gSpecialBattlePtr) == 8) || (*(s32 *)(*(s32 *)gSpecialBattlePtr) == 6)) || ((*(s32 *)(*(s32 *)gSpecialBattlePtr) == 5) || (*(s32 *)(*(s32 *)gSpecialBattlePtr) == 3))) || ((*(s32 *)(*(s32 *)gSpecialBattlePtr) == 2) || (*(s32 *)(*(s32 *)gSpecialBattlePtr) == 1)))) {
                M(s32, v4, 0x54) = 1;
            } else {
                M(s32, v4, 0x54) = 0;
            }
            M(s32, v4, 0x16c) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_01006380(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(a0, 6, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                *(f32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)fxStatusIconAlphaPtr))[*(s32 *)a0]) = (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f));
            } else if (!(M(s32, v4, 0x16c) || (M(s32, a0, 0x28) != M(s32, v8, 0x44)))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            SePlayHeld(0x1f9, 0);
            M(s32, a0, 0xa8) = ((s32)((((double)(atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(Block12, a0, 140) = M(Block12, a0, 128);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                func_01009DE0(a0);
                M(s32, a0, 0x104) = BtlMod100Move63Draw;
                M(s32, a0, 0x3c) = 0;
                EnvStageSetFlags(0);
                EnvSkySetColor(0.0f, 0.0f, 0.0f);
                M(s32, a0, 0x8) = ((M(s32, a0, 0x8)) & (-5));
                *(s32 *)(*(s32 *)btlFlareStrengthPtr) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
        case 4:
            M(f32, a0, 0x80) = (M(f32, a0, 0x80) + (njSin(M(s32, a0, 0xa8)) * 2e+01f));
            M(f32, a0, 0x88) = (M(f32, a0, 0x88) + (njCos(M(s32, a0, 0xa8)) * 2e+01f));
            if (M(s32, a0, 0x54) == 4) {
                if (M(s32, a0, 0x4c) >= 17) {
                    CameraStart(0, 0, a0, BtlMod100CameraShot11);
                    M(s32, a0, 0x4c) = 0;
                    M(s32, a0, 0x54)++;
                }
            } else if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, a0, 0x3c) = 0;
                func_010092E8(a0);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 5:
            if (M(s32, a0, 0x4c) == 1) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, v4, 0x68) = M(s32, a0, 0x28);
                M(s32, a0, 0xa8) = ((s32)((((double)(atan2f((-(M(f32, vC, 0x80))), (-(M(f32, vC, 0x88)))))) * 65536.0) / 6.283184));
                M(f32, a0, 0x80) = (M(f32, vC, 0x80) - (njSin(M(s32, a0, 0xa8)) * 3e+02f));
                M(f32, a0, 0x88) = (M(f32, vC, 0x88) - (njCos(M(s32, a0, 0xa8)) * 3e+02f));
                M(s32, v4, 0x5c) = 2;
                BtlUnitsSetSpeed(a0, 2, 1.0f);
                EnvStageSetFlags(1);
                EnvSkySetColor(1.0f, 1.0f, 1.0f);
                M(s32, a0, 0x8) = ((M(s32, a0, 0x8)) | 4);
                *(f32 *)(*(s32 *)btlFlareStrengthPtr) = 1.0f;
            } else if (!(M(s32, v4, 0x5c))) {
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 6:
            if (M(s32, a0, 0x4c) >= 48) {
                CameraStart(0, 0, a0, BtlMod100CameraShot12);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            v10 = 0;
            while (v10 < 4) {
                ((struct { u8 pad[108]; struct { s32 a; u8 p[20]; } e[1]; } *)v4)->e[v10].a = 0;
                v10 = (v10 + 1);
            }
            BtlUnitsSetSpeed(a0, 1, 1.0f);
            if (M(s32, v4, 0x54)) {
                BtlUnitsSetSpeed(a0, 2, 0.0f);
            }
            M(f32, a0, 0x3c) = 0.5f;
            M(f32, a0, 0x80) = M(f32, vC, 0x80);
            M(f32, a0, 0x88) = M(f32, vC, 0x88);
            M(s32, a0, 0x28) = M(s32, v4, 0x8);
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0xc);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                CameraStart(0, 32, a0, BtlMod100CameraShot13);
            }
            if (BtlMotionEventFind(a0, 1, 0)) {
                BtlFadeStart(1, 0xc0ffffff, 0xffffff, 16);
                if (!(M(s32, v4, 0x54))) {
                    UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 3);
                }
            }
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                CameraStart(0, 0, a0, BtlMod100CameraShot14);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0xa8) = M(s32, v4, 0xc8);
            M(s32, a0, 0x28) = M(s32, v4, 0x10);
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x14);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                CameraStart(0, 64, a0, BtlMod100CameraShot15);
            }
            if (BtlMotionEventFind(a0, 1, 0)) {
                BtlFadeStart(1, 0xc0ffffff, 0xffffff, 16);
                if (!(M(s32, v4, 0x54))) {
                    UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 3);
                }
            }
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                CameraStart(0, 0, a0, BtlMod100CameraShot16);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 4:
        switch (M(s32, a0, 0x54)) {
        case 0:
            CameraStart(0, 32, a0, BtlMod100CameraShot17);
            M(s32, a0, 0xa8) = M(s32, v4, 0x98);
            M(s32, a0, 0x28) = M(s32, v4, 0x18);
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x1c);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 1, 0)) {
                BtlFadeStart(1, 0xc0ffffff, 0xffffff, 16);
                if (!(M(s32, v4, 0x54))) {
                    UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 3);
                }
            }
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                CameraStart(0, 0, a0, BtlMod100CameraShot18);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 5:
        switch (M(s32, a0, 0x54)) {
        case 0:
            CameraStart(0, 96, a0, BtlMod100CameraShot19);
            M(s32, a0, 0xa8) = M(s32, v4, 0xb0);
            M(f32, a0, 0x80) = M(f32, v4, 0xa4);
            M(f32, a0, 0x88) = M(f32, v4, 0xac);
            M(s32, a0, 0x28) = M(s32, v4, 0x20);
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x24);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (((M(s32, a0, 0x60)) & 2)) {
                M(f32, a0, 0x80) = (M(f32, a0, 0x80) + (njSin(M(s32, a0, 0xa8)) * 2.5f));
                M(f32, a0, 0x88) = (M(f32, a0, 0x88) + (njCos(M(s32, a0, 0xa8)) * 2.5f));
            }
            if (BtlMotionEventFind(a0, 1, 0)) {
                BtlFadeStart(1, 0xc0ffffff, 0xffffff, 16);
                if (!(M(s32, v4, 0x54))) {
                    BtlUnitHitAreaTargets(a0, 0);
                }
            }
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                CameraStart(0, 64, a0, BtlMod100CameraShot20);
                func_010092E8(a0);
                M(s32, v4, 0x5c) = 4;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (!(M(s32, v4, 0x5c))) {
                if (M(s32, v4, 0x54)) {
                    CameraStart(7, 0, 0, 0);
                }
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 6:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, v4, 0x54)) {
                CameraStart(1, 64, 0, 0);
                UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 2);
                UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 2);
                UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 2);
                BtlUnitHitAreaTargets(a0, 0);
            }
            M(s32, a0, 0x28) = M(s32, v4, 0x28);
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x2c);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (((M(s32, a0, 0x60)) & 2)) {
                M(f32, a0, 0x80) = (M(f32, a0, 0x80) + (njSin(((M(s32, a0, 0xa8)) + 0x8000)) * 2e+01f));
                M(f32, a0, 0x88) = (M(f32, a0, 0x88) + (njCos(((M(s32, a0, 0xa8)) + 0x8000)) * 2e+01f));
            }
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                if (!(M(s32, v4, 0x54))) {
                    CameraStart(1, 64, 0, 0);
                }
                M(s32, a0, 0x28) = M(s32, v8, 0x38);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) < 32) {
                BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                BtlUnitsSetSpeed(a0, 3, 1.0f);
                *(f32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)fxStatusIconAlphaPtr))[*(s32 *)a0]) = (((f32)(M(s32, a0, 0x4c))) / 32.0f);
            } else {
                M(s32, a0, 0x104) = 0;
                BtlUnitsSetSpeed(0, 7, 1.0f);
                *(f32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)fxStatusIconAlphaPtr))[*(s32 *)a0]) = 1.0f;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 7:
        if (M(s32, a0, 0x4c) >= 3) {
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v20), 1);
                M(f32, a0, 0x8c) = v20[0];
                M(f32, a0, 0x94) = v20[1];
            }
            BtlChrStartRecovery(a0);
            func_01006988(a0);
        }
        return;
    }
    func_010091C0(a0);
    func_010093F0(a0);
    func_01009EC0(a0);
}
