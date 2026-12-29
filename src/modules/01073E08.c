#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern s32 func_010734C8(s32);
extern s32 func_01073BD0(s32);
extern s32 BtlMod107Move92Draw();
extern s32 func_01074D68(s32);
extern s32 func_010752D8(s32);
extern s32 BtlMod107CameraShot();
extern s32 BtlMod107CameraShot2();
extern s32 BtlMod107CameraShot3();

void BtlMod107Move92Proc(s32 a0) {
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
            CameraStart(0, 64, a0, BtlMod107CameraShot);
            M(s32, a0, 0x118) = BattleAlloc(0x168);
            v4 = M(s32, a0, 0x118);
            vC = 0;
            while (vC < 12) {
                ((struct { u8 pad[204]; struct { s32 a; u8 p[4]; } e[1]; } *)v4)->e[vC].a = 0;
                vC = (vC + 1);
            }
            M(s32, v4, 0x15c) = -1;
            M(s32, v4, 0x164) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_010734C8(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 1, 1.0f);
            } else if (!(M(s32, v4, 0x164) || (M(s32, a0, 0x28) != M(s32, v8, 0x44)))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                SePlayHeld(0x391, 0);
                M(s32, a0, 0x4c) = -40;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x4c) >= 0) {
                M(s32, a0, 0x28) = *(s32 *)v4;
                M(s32, a0, 0x2c) = 0;
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
        case 2:
        case 3:
            if (BtlMotionEventFind(a0, 3, 0)) {
                if (M(s32, a0, 0x54) == 1) {
                    M(s32, v4, 0xc8) = 1;
                    M(s32, a0, 0x104) = BtlMod107Move92Draw;
                } else if (M(s32, a0, 0x54) == 2) {
                    M(s32, v4, 0xc8) = 2;
                } else if (M(s32, a0, 0x54) == 3) {
                    CameraStart(0, 48, a0, BtlMod107CameraShot2);
                }
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 4:
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(a0, 2, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
            }
            if (BtlMotionEventFind(a0, 3, 0)) {
                func_01074D68(a0);
                CameraStart(0, 128, a0, BtlMod107CameraShot3);
                BtlCamShakeStart(20, 5e+01f, 15.0f, 4e+01f, 1e+01f, 0);
                M(s32, a0, 0x54)++;
            }
            break;
        case 5:
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, a0, 0x3c) = 0;
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 6:
            if (M(s32, v4, 0x90) >= 12) {
                BtlCamShakeStart(40, 15.0f, 0.0f, 1e+01f, 0.0f, 0);
                M(f32, a0, 0x3c) = 0.5f;
                M(s32, a0, 0x54)++;
            }
            break;
        case 7:
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, v4, 0xc8) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                M(s32, a0, 0x28) = M(s32, v8, 0x38);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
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
                CameraStart(1, 64, 0, 0);
                BtlUnitsSetSpeed(0, 7, 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 3:
        if (M(s32, a0, 0x4c) >= 4) {
            M(Block12, a0, 140) = M(Block12, a0, 128);
            BtlChrStartRecovery(a0);
            func_01073BD0(a0);
        }
        return;
    }
    func_010752D8(a0);
}
