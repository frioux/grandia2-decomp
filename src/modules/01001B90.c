#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[13]; } Block52;

extern u8 btlUnitsPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_01001550(s32);
extern s32 func_01001A60(s32);
extern s32 BtlMod100Move62Draw();
extern s32 func_01003448(s32);
extern s32 func_01003618(s32);
extern s32 func_01004630(s32);
extern s32 BtlMod100Move62Reaction3();
extern s32 BtlMod100Move62Reaction4();
extern s32 BtlMod100CameraShot();
extern s32 BtlMod100CameraShot2();
extern s32 BtlMod100CameraShot3();
extern s32 BtlMod100CameraShot4();

void BtlMod100Move62Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10[4];
    s32 v20[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!ActionPartyMoveBegin(a0)) return;
            CameraStart(0, 64, a0, BtlMod100CameraShot);
            M(s32, a0, 0x118) = BattleAlloc(0x184);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x12c) = 0;
            M(s32, v4, 0xdc) = 0;
            M(s32, v4, 0x154) = 0;
            M(s32, v4, 0x180) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_01001550(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 1, 1.0f);
            } else if (!(M(s32, v4, 0x180) || (M(s32, a0, 0x28) != M(s32, v8, 0x44)))) {
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            switch (M(s32, a0, 0x4c)) {
            case 1:
                ModelTexIdAdd(*(s32 *)v4, 1);
                break;
            case 2:
                v10[0] = M(s32, v8, 0x28);
                M(Block52, v4, 12) = M(Block52, v4, 116) = *(Block52 *)ModelNodeGet(M(s32, a0, 0x20), ((u8 *)v10));
                v10[0] = ((M(s32, v8, 0x28)) + 1);
                M(Block52, v4, 64) = M(Block52, v4, 168) = *(Block52 *)ModelNodeGet(M(s32, a0, 0x20), ((u8 *)v10));
                M(s32, v4, 0x38) = (v4 + 64);
                M(s32, v4, 0xa0) = (v4 + 168);
                break;
            case 3:
                v20[0] = (v4 + 12);
                v20[1] = (v4 + 116);
                ModelSwapNode(v4, ((u8 *)v20), 17);
                ModelSwapNode(v4, (((u8 *)v20) + 4), 24);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                break;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            SePlayHeld(0x1f6, 0);
            M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            M(s32, a0, 0x20) = *(s32 *)v4;
            M(s32, a0, 0x28) = M(s32, v4, 0x4);
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x8);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            ModelToggleNodeHidden(*(s32 *)v4, 17);
            ModelToggleNodeHidden(*(s32 *)v4, 20);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, a0, 0x3c) = 0;
                func_01003448(a0);
                M(s32, a0, 0x104) = BtlMod100Move62Draw;
                CameraStart(0, 0, a0, BtlMod100CameraShot2);
                SePlayHeld(0x201, 0);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) == 64) {
                M(s32, v4, 0x12c)++;
            }
            break;
        }
        break;
    case 2:
        if (M(s32, vC, 0x4)) {
            vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, vC, 0x4)]);
        }
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(f32, a0, 0x3c) = 0.5f;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                CameraStart(0, 0, a0, BtlMod100CameraShot3);
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            SePlayHeld(0x1f7, 0);
            BtlUnitsSetSpeed(0, 7, 0.0f);
            BtlUnitsSetSpeed(a0, 3, 1.0f);
            M(f32, vC, 0x84) = (M(f32, vC, 0x84) + 5.04e+03f);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 3:
            if (M(s32, a0, 0x4c) == 28) {
                SePlayHeld(0x1f8, 0);
            }
            if (BtlMotionEventFind(a0, 3, 0)) {
                CameraStart(1, 64, 0, 0);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x50) = 20;
                M(s32, a0, 0x4c) = 0;
            }
            if (BtlMotionEventFind(a0, 1, 0)) {
                CameraStart(0, 32, a0, BtlMod100CameraShot4);
                UnitHitReaction((s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]), (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 3);
                if (M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]), 0x4)) {
                    UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 0);
                }
                BtlUnitSetReactionHandler(vC, BtlMod100Move62Reaction3);
                M(s32, v4, 0xdc) = 1;
            }
            break;
        }
        if (!(!(M(s32, v4, 0xdc)) || !(M(f32, vC, 0x84) < 0.0f))) {
            M(f32, vC, 0x84) = (0.0f - M(f32, vC, 0x84));
            M(f32, vC, 0x10c) = (M(f32, vC, 0x10c) * -0.3f);
            M(f32, vC, 0x108) = (M(f32, vC, 0x108) * 0.75f);
            PtclBtlDustSpawn(128, M(f32, vC, 0x80), M(f32, vC, 0x88), 0);
            BtlUnitHitAreaTargets(a0, 0);
            BtlUnitSetReactionHandler(vC, BtlMod100Move62Reaction4);
            M(s32, v4, 0xdc) = 0;
        }
        break;
    case 10:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(f32, a0, 0x80) = (M(f32, vC, 0x80) - (njSin(M(s32, a0, 0xa8)) * (M(f32, a0, 0x70) + M(f32, vC, 0x70))));
            M(f32, a0, 0x88) = (M(f32, vC, 0x88) - (njCos(M(s32, a0, 0xa8)) * (M(f32, a0, 0x70) + M(f32, vC, 0x70))));
            BtlMotionSetTime(a0, (BtlMotionKeyTime(a0, 3, 0) + 0.5f));
            BtlUnitPartDispSet(a0, 16, 1);
            BtlUnitPartDispSet(a0, 17, 0);
            BtlUnitPartDispSet(a0, 20, 0);
            M(f32, a0, 0x3c) = 0.5f;
            CameraStart(0, 0, a0, BtlMod100CameraShot3);
            M(s32, a0, 0x54)++;
            break;
        case 1:
            SePlayHeld(0x1f7, 0);
            BtlUnitsSetSpeed(0, 7, 0.0f);
            BtlUnitsSetSpeed(a0, 3, 1.0f);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 2:
            if (M(s32, a0, 0x4c) == 28) {
                SePlayHeld(0x1f8, 0);
            }
            if (BtlMotionEventFind(a0, 3, 0)) {
                CameraStart(1, 64, 0, 0);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x50) = 20;
                M(s32, a0, 0x4c) = 0;
            }
            if (BtlMotionEventFind(a0, 1, 0)) {
                CameraStart(0, 32, a0, BtlMod100CameraShot4);
                BtlUnitHitAreaTargets(a0, 0);
            }
            break;
        }
        break;
    case 20:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                M(s32, a0, 0x20) = M(s32, v8, 0x8);
                M(s32, a0, 0x28) = M(s32, v8, 0x38);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0xa8) = (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff);
                BtlUnitMoveDir(a0, ((M(s32, a0, 0xa8)) + 0x8000), 36.0f, 3);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 1:
            if (M(s32, a0, 0x4c) < 32) {
                BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                BtlUnitsSetSpeed(a0, 3, 1.0f);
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
    case 21:
        if (M(s32, a0, 0x4c) >= 3) {
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v20), 1);
                M(f32, a0, 0x8c) = *(f32 *)&v20[0];
                M(f32, a0, 0x94) = *(f32 *)&v20[1];
            }
            BtlChrStartRecovery(a0);
            func_01001A60(a0);
            return;
        }
        break;
    }
    func_01003618(a0);
    func_01004630(a0);
}

