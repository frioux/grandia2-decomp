#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_01082568(s32);
extern s32 func_01082878(s32);
extern s32 BtlMod108Move98Draw();
extern s32 func_01084190(s32);
extern s32 func_010843B8(s32);
extern s32 func_01084AC0(s32);
extern s32 func_01084CD8(s32);
extern s32 FxMod108Spawn(s32, s32, s32, s32);
extern s32 func_01085D30(s32);
extern s32 BtlMod108CameraShot();
extern s32 BtlMod108CameraShot2();
extern s32 BtlMod108CameraShot3();

void BtlMod108Move98Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    f32 v30[4];
    f32 v40[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!ActionPartyMoveBegin(a0)) return;
            CameraStart(4, 64, a0, 0);
            M(s32, a0, 0x118) = BattleAlloc(0x9a8);
            v4 = M(s32, a0, 0x118);
            func_01084CD8((v4 + 0x83c));
            M(s32, v4, 0x1c) = 0;
            v10 = 0;
            while (v10 < 32) {
                ((struct { u8 pad[60]; struct { s32 a; u8 p[60]; } e[1]; } *)v4)->e[v10].a = 0;
                v10 = (v10 + 1);
            }
            M(s32, v4, 0x14) = 0;
            M(s32, v4, 0x9a4) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x28) = M(s32, v8, 0x4c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x84);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_01082568(a0);
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 3, 1.0f);
            } else if (!(M(s32, v4, 0x9a4))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            SePlayHeld(0x3a3, 0);
            SePlayHeld(0x3aa, 0);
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
                SePlayHeld(0x3b0, 0);
                CameraStart(0, 32, a0, BtlMod108CameraShot);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
                M(s32, v4, 0x18) = 8;
                func_01084190(a0);
                M(s32, a0, 0x104) = BtlMod108Move98Draw;
            }
            break;
        case 2:
            if (M(s32, v4, 0x14) < 6) {
                if (M(s32, v4, 0x18) >= 8) {
                    v10 = ((s32)(((((f32)syRand()) / 32768.0f) * 8192.0f) + 4096.0f));
                    v40[0] = njCos(v10);
                    v40[1] = njSin(v10);
                    v10 = ((s32)((((f32)syRand()) / 32768.0f) * 21845.0f));
                    v40[2] = (v40[0] * njCos((M(s32, a0, 0xa8) + ({ v10 + 0x5556; }))));
                    v40[0] = (v40[0] * njSin((M(s32, a0, 0xa8) + ({ v10 + 0x5556; }))));
                    if ((((f32)syRand()) / 32768.0f) < 0.5f) {
                        SePlayEx(0x3ab, 8, ((v10 + 0x5556) / 0x100), 0);
                    } else {
                        SePlayEx(0x3ac, 8, ((v10 + 0x5556) / 0x100), 0);
                    }
                    *(Block12 *)((u8 *)v20) = M(Block12, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]), 128);
                    v10 = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
                    v20[0] = (v20[0] + (njSin(v10) * ((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]), 0x70) - 5e+01f) + ((((f32)syRand()) / 32768.0f) * 1e+02f))));
                    v20[2] = (v20[2] + (njCos(v10) * ((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]), 0x70) - 5e+01f) + ((((f32)syRand()) / 32768.0f) * 1e+02f))));
                    v20[1] = 0;
                    *(Block12 *)((u8 *)v30) = M(Block12, a0, 128);
                    v30[0] = (v30[0] + (v40[0] * 5e+01f));
                    v30[2] = (v30[2] + (v40[2] * 5e+01f));
                    FxMod108Spawn(v4, ((u8 *)v20), ((u8 *)v30), ((u8 *)v40));
                    M(s32, v4, 0x14)++;
                    M(s32, v4, 0x18) = 0;
                }
                M(s32, v4, 0x18)++;
            } else {
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 3:
            if (M(s32, a0, 0x4c) >= 64) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            CameraStart(0, 0, a0, BtlMod108CameraShot2);
            M(s32, a0, 0x28) = M(s32, v8, 0x3c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x74);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlUnitMoveToward(a0, (vC + 128), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), (M(f32, vC, 0x70) + 2e+02f), 0)) {
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            M(s32, a0, 0x28) = M(s32, v8, 0x6c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0xa4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(f32, a0, 0x108) = ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f));
            if (12.0f < M(f32, a0, 0x108)) {
                M(f32, a0, 0x108) = ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f));
                if (12.0f < M(f32, a0, 0x108)) {
                    M(f32, a0, 0x108) = 12.0f;
                }
            }
            M(s32, a0, 0x54)++;
        case 3:
            if (0.0f < M(f32, a0, 0x108)) {
                BtlUnitMoveToward(a0, (vC + 128), M(f32, a0, 0x108), 0.0f, 0);
                M(f32, a0, 0x108) = (M(f32, a0, 0x108) - (((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)) / 2e+01f));
            }
            if (BtlMotionEventFind(a0, 1, 0)) {
                SePlayHeld(0x3af, (vC + 128));
                BtlHitResolve(a0, vC, ((s32)((((double)atan2f((M(f32, a0, 0x80) - M(f32, vC, 0x80)), (M(f32, a0, 0x88) - M(f32, vC, 0x88)))) * 65536.0) / 6.283184)));
                M(s32, v4, 0x1c) = 0;
                func_010843B8(a0);
                CameraStart(0, 32, a0, BtlMod108CameraShot3);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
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
    case 4:
        if (M(s32, a0, 0x4c) >= 4) {
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v20), 1);
                M(f32, a0, 0x8c) = v20[0];
                M(f32, a0, 0x94) = v20[1];
            }
            BtlChrStartRecovery(a0);
            func_01082878(a0);
        }
        return;
    }
    func_01085D30(v4);
    func_01084AC0(a0);
}
