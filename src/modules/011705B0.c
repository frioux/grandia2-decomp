#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern s32 func_01170108(s32);
extern s32 func_011704C8(s32);
extern s32 BtlMod117Draw();
extern s32 func_011714B0(s32);
extern s32 BtlMod117CameraShot();

void func_011705B0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlEnemyMoveBegin(a0))) return;
            CameraStart(0, 64, a0, BtlMod117CameraShot);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x118) = BattleAlloc(112);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x24) = 1;
            M(s32, a0, 0x54)++;
        case 1:
            func_01170108(a0);
            BtlUnitTurnToTarget(a0);
            if (!((M(s32, a0, 0x4c) < 65) || M(s32, v4, 0x24))) {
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
            M(s32, a0, 0x28) = M(s32, v4, 0x1c);
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x20);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, *(s32 *)v4, 0x18) = M(s32, a0, 0xa8);
                v10 = UnitPartPosition(*(s32 *)a0, 31);
                M(f32, *(s32 *)v4, 0x8) = M(f32, v4, 0x40) = M(f32, v4, 0x30) = *(f32 *)v10;
                M(f32, *(s32 *)v4, 0x8) = M(f32, v4, 0x44) = M(f32, v4, 0x34) = M(f32, v10, 0x4);
                M(f32, *(s32 *)v4, 0x8) = M(f32, v4, 0x48) = M(f32, v4, 0x38) = M(f32, v10, 0x8);
                M(f32, v4, 0x4c) = 1.0f;
                M(f32, v4, 0x64) = (((njSqrt((((M(f32, vC, 0x80) - M(f32, v4, 0x40)) * (M(f32, vC, 0x80) - M(f32, v4, 0x40))) + ((M(f32, vC, 0x88) - M(f32, v4, 0x48)) * (M(f32, vC, 0x88) - M(f32, v4, 0x48))))) * 0.5f) * 2e+01f) / njSqrt((((njSqrt((((M(f32, vC, 0x80) - M(f32, v4, 0x40)) * (M(f32, vC, 0x80) - M(f32, v4, 0x40))) + ((M(f32, vC, 0x88) - M(f32, v4, 0x48)) * (M(f32, vC, 0x88) - M(f32, v4, 0x48))))) * 0.5f) * (njSqrt((((M(f32, vC, 0x80) - M(f32, v4, 0x40)) * (M(f32, vC, 0x80) - M(f32, v4, 0x40))) + ((M(f32, vC, 0x88) - M(f32, v4, 0x48)) * (M(f32, vC, 0x88) - M(f32, v4, 0x48))))) * 0.5f)) + 1e+04f)));
                M(s32, v4, 0x54) = ((s32)(njSqrt((((M(f32, vC, 0x80) - M(f32, v4, 0x40)) * (M(f32, vC, 0x80) - M(f32, v4, 0x40))) + ((M(f32, vC, 0x88) - M(f32, v4, 0x48)) * (M(f32, vC, 0x88) - M(f32, v4, 0x48))))) / M(f32, v4, 0x64)));
                M(s32, v4, 0x2c) = FxTrailCreate((v4 + 64), (v4 + 76), 32, 4, (M(f32, M(s32, *(s32 *)v4, 0x4), 0x14) * 0.125f), 0.0f);
                PointTrailSetColors(M(s32, v4, 0x2c), 0xff708078, 0x708078);
                M(s32, v4, 0x50) = 0;
                M(s32, v4, 0x60) = 0;
                M(s32, a0, 0x104) = BtlMod117Draw;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            func_011714B0(a0);
            if (!(!(M(f32, v4, 0x4c) <= 0.0f) || !(M(f32, v4, 0x60) <= 0.0f))) {
                sdStop(M(s32, v4, 0x68));
                sdStop(M(s32, v4, 0x6c));
                M(s32, a0, 0x104) = 0;
                PointTrailFree(M(s32, v4, 0x2c));
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 2:
        if (M(s32, a0, 0x4c) >= 4) {
            CameraStart(1, 64, 0, 0);
            M(s32, a0, 0x28) = M(s32, v8, 0x28);
            M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(Block12, a0, 140) = M(Block12, a0, 128);
            BtlEnemyStartRecovery(a0);
            func_011704C8(a0);
        }
        break;
    }
}
