#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern s32 func_01140BC0(s32);
extern s32 BtlMod114Move1Draw();

void BtlMod114Move1Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10[4];
    v4 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    v8 = M(s32, a0, 0x120);
    vC = M(s32, a0, 0x118);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlEnemyMoveBegin(a0))) return;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x118) = BattleAlloc(40);
            vC = M(s32, a0, 0x118);
            M(s32, vC, 0x10) = 1;
            M(s32, a0, 0x54)++;
        case 1:
            func_01140BC0(a0);
            BtlUnitTurnToTarget(a0);
            if (!((M(s32, a0, 0x4c) < 65) || M(s32, vC, 0x10))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0xa8) = ((s32)((((double)(atan2f((M(f32, v4, 0x80) - M(f32, a0, 0x80)), (M(f32, v4, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
            M(s32, a0, 0x28) = M(s32, vC, 0x4);
            M(s32, a0, 0x2c) = M(s32, vC, 0x8);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, vC, 0xc);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if ((BtlMotionKeyTime(a0, 3, 0) <= (M(f32, a0, 0x38) + 0.5f))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            v10[0] = v10[1] = v10[2] = 0.0f;
            *(s32 *)&v10[3] = 18;
            BtlUnitCalcModelPoints(a0, ((u8 *)v10), 1);
            M(f32, *(s32 *)vC, 0x8) = v10[0];
            M(f32, *(s32 *)vC, 0xc) = v10[1];
            M(f32, *(s32 *)vC, 0x10) = v10[2];
            M(s32, *(s32 *)vC, 0x14) = 0;
            v10[0] = v10[1] = v10[2] = 0.0f;
            *(s32 *)&v10[3] = 1;
            BtlUnitCalcModelPoints(v4, ((u8 *)v10), 1);
            M(f32, vC, 0x20) = (njSqrt((((M(f32, v4, 0x80) - M(f32, *(s32 *)vC, 0x8)) * (M(f32, v4, 0x80) - M(f32, *(s32 *)vC, 0x8))) + ((M(f32, v4, 0x88) - M(f32, *(s32 *)vC, 0x10)) * (M(f32, v4, 0x88) - M(f32, *(s32 *)vC, 0x10))))) / 15.0f);
            M(f32, vC, 0x14) = ((v10[0] - M(f32, *(s32 *)vC, 0x8)) / M(f32, vC, 0x20));
            M(f32, vC, 0x18) = (((v10[1] - M(f32, *(s32 *)vC, 0xc)) / M(f32, vC, 0x20)) - ((M(f32, vC, 0x20) / 2.0f) * -2.0f));
            M(f32, vC, 0x1c) = ((v10[2] - M(f32, *(s32 *)vC, 0x10)) / M(f32, vC, 0x20));
            M(s32, a0, 0x104) = BtlMod114Move1Draw;
            M(f32, vC, 0x20) = (M(f32, vC, 0x20) - 2.0f);
            M(s32, vC, 0x24) = FxTrailCreate(((*(s32 *)vC) + 8), 0, 16, 8, (M(f32, M(s32, *(s32 *)vC, 0x4), 0x14) * 0.5f), 0.0f);
            PointTrailSetColors(M(s32, vC, 0x24), 0xff606080, 0x606080);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            M(f32, vC, 0x18) = (M(f32, vC, 0x18) + -2.0f);
            M(f32, *(s32 *)vC, 0x8) = (M(f32, *(s32 *)vC, 0x8) + M(f32, vC, 0x14));
            M(f32, *(s32 *)vC, 0xc) = (M(f32, *(s32 *)vC, 0xc) + M(f32, vC, 0x18));
            M(f32, *(s32 *)vC, 0x10) = (M(f32, *(s32 *)vC, 0x10) + M(f32, vC, 0x1c));
            M(s32, *(s32 *)vC, 0x14) = (((M(s32, *(s32 *)vC, 0x14)) + 0x1000) & 0xffff);
            if ((((f32)((M(s32, a0, 0x4c)) + 1)) >= M(f32, vC, 0x20))) {
                BtlHitResolve(a0, v4, ((s32)((((double)(atan2f((M(f32, a0, 0x80) - M(f32, v4, 0x80)), (M(f32, a0, 0x88) - M(f32, v4, 0x88))))) * 65536.0) / 6.283184)));
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) >= 16) {
                PointTrailFree(M(s32, vC, 0x24));
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        M(s32, a0, 0x28) = M(s32, v8, 0x28);
        M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
        M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
        M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
        M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
        M(Block12, a0, 140) = M(Block12, a0, 128);
        BtlEnemyStartRecovery(a0);
        BattleFree(*(s32 *)vC);
        BattleFree(M(s32, vC, 0x4));
        BattleFree(M(s32, vC, 0x8));
        BattleFree(M(s32, vC, 0xc));
        BattleFree(M(s32, a0, 0x118));
        break;
    }
}
