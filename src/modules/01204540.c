#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern s32 func_012037A0(s32);
extern s32 func_01204008(s32);
extern s32 func_01204CA0(s32, s32);
extern s32 BtlMod120Move2Draw();
extern s32 BtlMod120CameraShot();

void BtlMod120Move2Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlEnemyMoveBegin(a0))) {
                return;
            } else {
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x118) = BattleAlloc(0x6ec);
                v4 = M(s32, a0, 0x118);
                M(s32, v4, 0x3c) = 1;
                M(f32, v4, 0x40) = ((f32)(((struct { u8 pad[0x100]; struct { s16 a; u8 p[58]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)].a));
                CameraStart(5, 64, a0, 0);
                M(s32, a0, 0x54)++;
            }
        case 1:
            func_01204008(a0);
            BtlUnitTurnToTarget(a0);
            if (!((M(s32, a0, 0x4c) < 65) || M(s32, v4, 0x3c))) {
                CameraStart(0, 160, a0, BtlMod120CameraShot);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0xa8) = ((s32)((((double)(atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                func_012037A0(a0);
                M(s32, a0, 0x104) = BtlMod120Move2Draw;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(f32, v4, 0x44) = (M(f32, v4, 0x44) + 0.5f);
            if (M(f32, v4, 0x44) == 1.0f) {
                BtlUnitHitAreaTargets(a0, 0);
                BtlFadeStart(1, 0xff00c0c0, 0xc0c0, 32);
                M(s32, a0, 0x54)++;
                SePlayHeld(0x667, 0);
            }
            break;
        case 1:
            func_01204CA0(a0, v4);
            break;
        }
        break;
    case 3:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
            break;
        case 1:
            if (M(s32, a0, 0x4c) >= 4) {
                M(s32, a0, 0x28) = M(s32, v8, 0x28);
                M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(Block12, a0, 140) = M(Block12, a0, 128);
                BtlEnemyStartRecovery(a0);
                CameraStart(1, 64, 0, 0);
                njReleaseTexture((v4 + 52));
                njReleaseTexture((v4 + 32));
                BattleFree(M(s32, v4, 0x10));
                BattleFree(M(s32, v4, 0xc));
                BattleFree(M(s32, v4, 0x8));
                BattleFree(M(s32, v4, 0x4));
                BattleFree(*(s32 *)v4);
                BattleFree(M(s32, a0, 0x118));
            }
            break;
        }
        break;
    }
}
