#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern u8 gSpecialBattlePtr[];

void func_01100140(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    f32 v10[4];
    f32 v20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    f32 v30[4];
    v4 = M(s32, a0, 0x120);
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!BtlEnemyMoveBegin(a0)) return;
            *(Block12 *)((u8 *)v10) = M(Block12, v8, 128);
            *(s32 *)&v10[1] = 0;
            njUnitVector(((u8 *)v10));
            v20 = (-((((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)) * 32.0f) + M(f32, v8, 0x70)));
            if (v20 < -8e+02f) {
                v20 = -8e+02f;
            }
            v10[0] = (v10[0] * v20);
            v10[2] = (v10[2] * v20);
            M(f32, a0, 0x8c) = (M(f32, v8, 0x80) + v10[0]);
            M(s32, a0, 0x90) = 0;
            M(f32, a0, 0x94) = (M(f32, v8, 0x88) + v10[2]);
            M(s32, a0, 0x28) = M(s32, v4, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v4, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlUnitMoveToward(a0, (a0 + 140), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), (((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)) * 68.0f), 3)) {
                M(s32, a0, 0x54)++;
            }
            M(s32, a0, 0x6c)--;
            if (M(s32, a0, 0x6c) <= 0) {
                FxFailLabelShow(a0, (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v4)->e[M(s32, a0, 0x74)].a)) * 0.0001f));
            }
            break;
        case 2:
            M(s32, a0, 0x28) = M(s32, v4, 0x34);
            M(s32, a0, 0x2c) = M(s32, v4, 0x48);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x5c);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 3:
            if (BtlUnitMoveToward(a0, (a0 + 140), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 1)) {
                BtlUnitTurnToTarget(a0);
            }
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, a0, 0x54)++;
            }
            break;
        case 4:
            M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) | 1);
            M(s32, a0, 0x54)++;
        case 5:
            BtlUnitMoveToward(a0, (v8 + 128), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), M(f32, v8, 0x70), 1);
            if (BtlMotionEventFind(a0, 1, 0)) {
                if (BtlUnitAttackReaches(a0)) {
                    BtlHitResolve(a0, v8, ((s32)((((double)atan2f((M(f32, a0, 0x80) - M(f32, v8, 0x80)), (M(f32, a0, 0x88) - M(f32, v8, 0x88)))) * 65536.0) / 6.283184)));
                }
                M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) & 0xfffffffe);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0xc0) = 1;
                M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v4)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
                M(s32, a0, 0x54) = 1;
            }
            break;
        }
        break;
    case 1:
        if (!(M(s32, a0, 0x54)) || (M(f32, a0, 0x38) == M(f32, a0, 0x40))) {
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v30), 1);
                M(f32, a0, 0x8c) = v30[0];
                M(f32, a0, 0x94) = v30[1];
            }
            BtlUnitSetState(a0, 128);
        }
        break;
    }
}
