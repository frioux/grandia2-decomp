#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern s32 func_01052580(s32);
extern s32 func_01052A08(s32);
extern s32 BtlMod105Move80Draw();
extern s32 func_010539F8(s32);
extern s32 func_01053B50(s32);
extern s32 func_01054478(s32);
extern s32 BtlMod105CameraShot();
extern s32 BtlMod105CameraShot2();

void BtlMod105Move80Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(ActionPartyMoveBegin(a0))) return;
            CameraStart(0, 64, a0, BtlMod105CameraShot);
            M(s32, a0, 0x118) = BattleAlloc(0x2170);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x216c) = 1;
            M(s32, v4, 0x140) = 0;
            vC = 0;
            while (vC < 0x100) {
                ((struct { u8 pad[0x16c]; struct { s32 a; u8 p[28]; } e[1]; } *)v4)->e[vC].a = -0x100;
                vC = (vC + 1);
            }
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_01052580(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 1, 1.0f);
            } else if (!(M(s32, v4, 0x216c) || (M(s32, a0, 0x28) != M(s32, v8, 0x44)))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                SePlayHeld(0x368, 0);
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
            if (BtlMotionEventFind(a0, 3, 0)) {
                func_010539F8(a0);
                M(s32, a0, 0x104) = BtlMod105Move80Draw;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (BtlMotionEventFind(a0, 3, 0)) {
                SePlayHeld(0x369, 0);
                M(s32, v4, 0x140) = 2;
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                CameraStart(0, 0, a0, BtlMod105CameraShot2);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            vC = (v4 + 0x140);
            v10 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
            *(s32 *)vC = 3;
            M(f32, vC, 0x1c) = 24.0f;
            M(f32, vC, 0xc) = 1712.0f;
            M(f32, vC, 0x8) = (M(f32, v10, 0x80) - ((njSin(M(s32, vC, 0x14)) * M(f32, vC, 0x18)) * 24.0f));
            M(f32, vC, 0x10) = (M(f32, v10, 0x88) - ((njCos(M(s32, vC, 0x14)) * M(f32, vC, 0x18)) * 24.0f));
            BtlUnitsSetSpeed(0, 7, 0.0f);
            BtlUnitsSetSpeed(a0, 2, 1.0f);
            M(s32, a0, 0x54)++;
        case 1:
            if (!(M(s32, v4, 0x140))) {
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) < 32) {
                BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                BtlUnitsSetSpeed(a0, 2, 1.0f);
            } else {
                M(s32, a0, 0x104) = 0;
                BtlUnitsSetSpeed(0, 7, 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        CameraStart(1, 64, 0, 0);
        M(s32, a0, 0x28) = M(s32, v8, 0x38);
        M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
        M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
        M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
        M(Block12, a0, 140) = M(Block12, a0, 128);
        BtlChrStartRecovery(a0);
        func_01052A08(a0);
        break;
    }
    func_01053B50(a0);
    func_01054478(a0);
}
