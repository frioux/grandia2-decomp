#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[13]; } Block52;

extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_01000200(s32);
extern s32 func_01000468(s32);

void BtlMod100Move61Proc(s32 a0) {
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
            CameraStart(5, 64, a0, 0);
            M(s32, a0, 0x118) = BattleAlloc(224);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0xdc) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_01000200(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 3, 1.0f);
            } else if (!(M(s32, v4, 0xdc) || (M(s32, a0, 0x28) != M(s32, v8, 0x44)))) {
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
            M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            M(s32, a0, 0x28) = M(s32, v8, 0x3c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x74);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlUnitMoveToward(a0, (vC + 128), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 2.8e+02f, 0)) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            SePlayHeld(0x1f5, 0);
            M(s32, a0, 0x20) = *(s32 *)v4;
            M(s32, a0, 0x28) = M(s32, v4, 0x4);
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x8);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            BtlMotionSetTime(a0, (BtlMotionKeyTime(a0, 3, 0) + 0.5f));
            BtlMotionSetTime(a0, (BtlMotionKeyTime(a0, 3, 0) - 14.0f));
            ModelToggleNodeHidden(*(s32 *)v4, 17);
            ModelToggleNodeHidden(*(s32 *)v4, 20);
            BtlUnitPartDispSet(a0, 16, 1);
            BtlUnitPartDispSet(a0, 17, 0);
            BtlUnitPartDispSet(a0, 20, 0);
            M(s32, a0, 0x4c) = 0;
            if (2.3e+02f < njSqrt((((M(f32, vC, 0x80) - M(f32, a0, 0x80)) * (M(f32, vC, 0x80) - M(f32, a0, 0x80))) + ((M(f32, vC, 0x88) - M(f32, a0, 0x88)) * (M(f32, vC, 0x88) - M(f32, a0, 0x88)))))) {
                M(f32, a0, 0x108) = ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f));
                if (12.0f < M(f32, a0, 0x108)) {
                    M(f32, a0, 0x108) = 12.0f;
                }
            } else {
                M(s32, a0, 0x108) = 0;
            }
            M(s32, a0, 0x54)++;
        case 1:
            if (0.0f < M(f32, a0, 0x108)) {
                BtlUnitMoveToward(a0, (vC + 128), M(f32, a0, 0x108), 0.0f, 0);
                M(f32, a0, 0x108) = (M(f32, a0, 0x108) - (((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)) / 2e+01f));
            }
            if (BtlMotionEventFind(a0, 1, 0)) {
                M(s32, a0, 0x54)++;
                BtlUnitHitAreaTargets(a0, 0);
            }
            break;
        case 2:
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                M(s32, a0, 0x20) = M(s32, v8, 0x8);
                M(s32, a0, 0x28) = M(s32, v8, 0x38);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0xa8) = (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff);
                BtlUnitMoveDir(a0, ((M(s32, a0, 0xa8)) + 0x8000), 36.0f, 3);
                CameraStart(1, 64, 0, 0);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 3:
            if (M(s32, a0, 0x4c) < 32) {
                BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                BtlUnitsSetSpeed(a0, 3, 1.0f);
            } else {
                BtlUnitsSetSpeed(0, 7, 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 3:
        if (M(s32, a0, 0x4c) >= 3) {
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v20), 1);
                M(f32, a0, 0x8c) = *(f32 *)&v20[0];
                M(f32, a0, 0x94) = *(f32 *)&v20[1];
            }
            BtlChrStartRecovery(a0);
            func_01000468(a0);
            break;
        }
        break;
    }
}

