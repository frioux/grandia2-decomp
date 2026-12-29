#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 BtlMod19FMovePay(s32);
extern s32 BtlMod19FMoveRelease(s32);
extern s32 BtlMod19FMoveFinish(s32);
extern s32 func_019F8018(s32);
extern s32 func_019F8668(s32);
extern s32 BtlMod19FUnit4Attack1Draw();
extern s32 func_019F9550(s32);
extern s32 func_019F9820(s32);
extern s32 BtlMod19FCameraShot3();
extern s32 BtlMod19FCameraShot4();
extern s32 BtlMod19FCameraShot5();

void func_019F8880(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlMod19FMovePay(a0))) return;
            CameraStart(0, 64, a0, BtlMod19FCameraShot3);
            M(s32, a0, 0x118) = BattleAlloc(104);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x60) = 0;
            M(s32, v4, 0x3c) = 0;
            M(s32, v4, 0x64) = 1;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTargetAt(a0, 32, 0x100);
            func_019F8018(a0);
            if (!(M(s32, v4, 0x64))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x58) != *(s32 *)a0) {
                M(s32, a0, 0xa8) = ((s32)((((double)(atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
            }
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, v4, 0x60) = 1;
            M(s32, a0, 0x104) = BtlMod19FUnit4Attack1Draw;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                CameraStart(0, 32, a0, BtlMod19FCameraShot4);
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (BtlMotionEventFind(a0, 3, 0)) {
                CameraStart(0, 32, a0, BtlMod19FCameraShot5);
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            if (BtlMotionEventFind(a0, 3, 0)) {
                BtlCamShakeStart(30, 3e+01f, 0.0f, 3e+01f, 0.0f, 0);
                func_019F9550(a0);
                BtlUnitHitAreaTargets(a0, 0);
                M(s32, a0, 0x54)++;
            }
            break;
        case 4:
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, a0, 0x3c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 5:
            if (!(M(s32, v4, 0x3c))) {
                M(s32, a0, 0x104) = 0;
                M(f32, a0, 0x3c) = 0.5f;
                M(s32, a0, 0x54)++;
            }
            break;
        case 6:
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                CameraStart(1, 64, a0, 0);
                M(s32, a0, 0x28) = M(s32, v8, 0x28);
                M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
        }
        break;
    case 2:
        if (M(s32, a0, 0x4c) >= 4) {
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v10), 1);
                M(f32, a0, 0x8c) = v10[0];
                M(f32, a0, 0x94) = v10[1];
            }
            M(s32, a0, 0xc0) = 1;
            M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
            BtlMod19FMoveFinish(a0);
            BtlMod19FMoveRelease(a0);
            func_019F8668(a0);
        }
        return;
    }
    func_019F9820(a0);
}
