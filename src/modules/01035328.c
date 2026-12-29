#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

typedef struct { s32 w[13]; } Block52;

extern u8 btlUnitsPtr[];
extern s32 func_01034F58(s32);
extern s32 func_01035288(s32);
extern s32 BtlMod103Move73Draw();
extern s32 func_01036358(s32);
extern s32 func_01036B40(s32);
extern s32 func_01036CA0(s32);
extern s32 func_010371C8(s32);
extern s32 BtlMod103CameraShot();
extern s32 BtlMod103CameraShot2();

void BtlMod103Move73Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!ActionPartyMoveBegin(a0)) return;
            CameraStart(0, 64, a0, BtlMod103CameraShot);
            M(s32, a0, 0x118) = BattleAlloc(0xe8c);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x1c) = 0;
            M(s32, v4, 0x20) = 0;
            M(s32, v4, 0xe28) = 0;
            M(s32, v4, 0x24) = 0;
            v10[0] = (v4 + 40);
            vC = 0;
            while (vC < 128) {
                *(s32 *)v10[0] = 0;
                vC = (vC + 1);
                v10[0] = (v10[0] + 28);
            }
            M(s32, v4, 0xe88) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_01034F58(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 3, 1.0f);
            } else if (!(M(s32, v4, 0xe88) || (M(s32, a0, 0x28) != M(s32, v8, 0x44)))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        goto L742;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]), 0x80) - M(f32, a0, 0x80)), (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]), 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                v10[0] = 19;
                vC = ModelNodeGet(M(s32, a0, 0x20), ((u8 *)v10));
                M(Block52, v4, 0xe54) = *(Block52 *)vC;
                *(Block52 *)vC = *(Block52 *)(M(s32, v8, 0x34));
                M(f32, vC, 0x8) = M(f32, vC, 0xc) = M(f32, vC, 0x10) = 0.0f;
                M(s32, vC, 0x18) = M(s32, vC, 0x1c) = 0;
                M(s32, vC, 0x14) = 0x8000;
                M(s32, vC, 0x2c) = M(s32, v4, 0xe80);
                M(s32, vC, 0x30) = M(s32, v4, 0xe84);
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, v4, 0x1c) = 1;
                M(s32, a0, 0x104) = BtlMod103Move73Draw;
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, v4, 0x24) = 1;
                M(s32, a0, 0x54)++;
            }
            break;
        case 4:
            if (BtlMotionEventFind(a0, 3, 0)) {
                vC = 19;
                v10[1] = ModelNodeGet(M(s32, a0, 0x20), ((u8 *)&vC));
                *(Block52 *)v10[1] = M(Block52, v4, 0xe54);
                M(s32, v4, 0x24) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 5:
            if (BtlMotionEventFind(a0, 3, 0)) {
                CameraStart(0, 48, a0, BtlMod103CameraShot2);
                BtlCamShakeStart(16, 2e+01f, 0.0f, 1e+01f, 0.0f, 0);
                M(s32, a0, 0x4c) = -1;
                M(s32, a0, 0x54)++;
            }
            break;
        case 6:
            if (!(M(s32, a0, 0x4c))) {
                func_01036358(a0);
                M(s32, v4, 0x24) = 2;
            }
            if (M(f32, v4, 0xe28) <= 0.0f) {
                PointTrailFree(M(s32, v4, 0xe50));
                M(s32, v4, 0x24) = 0;
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 7:
            if (M(s32, a0, 0x4c) < 32) {
                BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                BtlUnitsSetSpeed(a0, 3, 1.0f);
            } else {
                CameraStart(1, 64, 0, 0);
                M(s32, a0, 0x28) = M(s32, v8, 0x38);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x104) = 0;
                BtlUnitsSetSpeed(0, 7, 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        goto L742;
    case 2:
        if (M(s32, a0, 0x4c) >= 4) {
            M(Block12, a0, 140) = M(Block12, a0, 128);
            BtlChrStartRecovery(a0);
            func_01035288(a0);
        }
        break;
        L742:;
    default:
        func_01036B40(a0);
        func_010371C8(a0);
        if (M(s32, v4, 0x24) == 1) {
            func_01036CA0(a0);
        } else if (!((M(s32, v4, 0x24) != 2) || ((M(s32, a0, 0x4c)) & 1))) {
            func_01036CA0(a0);
        }
        switch (M(s32, v4, 0x1c)) {
        case 1:
            M(f32, v4, 0x20) = (M(f32, v4, 0x20) + 0.125f);
            if (1.0f <= M(f32, v4, 0x20)) {
                M(f32, v4, 0x20) = 1.0f;
                M(s32, v4, 0x1c) = 2;
            }
            break;
        case 2:
            M(f32, v4, 0x20) = (M(f32, v4, 0x20) - 0.03125f);
            if (M(f32, v4, 0x20) <= 0.0f) {
                M(s32, v4, 0x20) = 0;
                M(s32, v4, 0x1c) = 0;
            }
            break;
        }
    }
}
