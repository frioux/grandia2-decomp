#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 BtlMod193MovePay(s32);
extern s32 BtlMod193MoveRelease(s32);

void func_01934D38(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10[4];
    v4 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[*(s32 *)(M(s32, a0, 0x11c))]);
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v4, 0x58)]);
    M(Block12, v4, 140) = M(Block12, v4, 128);
    M(Block12, v4, 128) = M(Block12, a0, 128);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlMod193MovePay(a0))) break;
            vC = M(s32, a0, 0x120);
            M(s32, a0, 0x28) = M(s32, vC, 0x2c);
            M(s32, a0, 0x2c) = M(s32, vC, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, vC, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x54)++;
        case 1:
            vC = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, v4, 0x120)))->e[M(s32, v4, 0x74)]);
            if (BtlUnitMoveToward(a0, (v8 + 128), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), ((M(f32, a0, 0x70) + M(f32, v8, 0x70)) + ((f32)(M(s16, vC, 0x20)))), 3)) {
                M(s32, a0, 0x54)++;
            }
            M(s32, v4, 0xa8) = M(s32, a0, 0xa8);
            M(s32, v4, 0x6c)--;
            if (M(s32, v4, 0x6c) <= 0) {
                vC = M(s32, v4, 0x120);
                FxFailLabelShow(v4, (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)vC)->e[M(s32, v4, 0x74)].a)) * 0.0001f));
                BtlMod193MoveRelease(a0);
            }
            break;
        case 2:
            vC = M(s32, v4, 0x120);
            M(s32, a0, 0x28) = M(s32, vC, 0x34);
            M(s32, a0, 0x2c) = M(s32, vC, 0x48);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, vC, 0x5c);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, v4, 0x60) = ((M(s32, v4, 0x60)) | 1);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 3:
            BtlUnitTurnToTarget(v4);
            M(s32, a0, 0xa8) = M(s32, v4, 0xa8);
            if (BtlMotionEventFind(a0, 1, 0)) {
                if (BtlUnitAttackReaches(v4)) {
                    BtlHitResolve(v4, v8, ((s32)((((double)(atan2f((M(f32, a0, 0x80) - M(f32, v8, 0x80)), (M(f32, a0, 0x88) - M(f32, v8, 0x88))))) * 65536.0) / 6.283184)));
                }
                M(s32, v4, 0x60) = ((M(s32, v4, 0x60)) & 0xfffffffe);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                vC = M(s32, v4, 0x120);
                M(s32, v4, 0xc0) = 1;
                M(f32, v4, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)vC)->e[M(s32, v4, 0x74)].a)) * 0.0001f);
                M(s32, a0, 0x54) = 1;
            }
            break;
        }
        break;
    case 1:
        if (!(M(s32, a0, 0x54)) || (M(f32, a0, 0x38) == M(f32, a0, 0x40))) {
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v10), 1);
                M(f32, a0, 0x8c) = v10[0];
                M(f32, a0, 0x94) = v10[1];
            }
            BtlMod193MoveRelease(a0);
        }
        break;
    }
    M(Block12, v4, 128) = M(Block12, v4, 140);
}
