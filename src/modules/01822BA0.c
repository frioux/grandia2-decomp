#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlAbortStatusPtr[];
extern s32 func_01823370(s32);
extern s32 func_01823538(s32);

void func_01822BA0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlEnemyMoveBegin(a0))) return;
            M(s32, a0, 0x118) = BattleAlloc(16);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0xc) = 1;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_01823370(a0);
            if (!(M(s32, v4, 0xc))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            v10 = M(s32, a0, 0x30);
            M(s32, a0, 0x30) = M(s32, v4, 0x8);
            v14 = BtlMotionKeyTime(a0, 3, 0);
            M(s32, a0, 0x30) = v10;
            EffectLoad(M(s32, a0, 0x78), a0, v14);
            if (M(s32, a0, 0x58) != *(s32 *)a0) {
                M(s32, a0, 0xa8) = ((s32)((((double)(atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
            }
            M(s32, a0, 0x54)++;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = M(s32, v4, 0x4);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x8);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            if (M(s32, a0, 0x58) != *(s32 *)a0) {
                M(s32, a0, 0xa8) = ((s32)((((double)(atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
            }
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                EffectAdvanceStep();
                M(s32, a0, 0x54)++;
            }
            break;
        }
        break;
    case 3:
        break;
    case 4:
        if (M(s32, M(s32, a0, 0x11c), 0x110) >= 4) {
            SoundSetVolume(126, 0, 230);
            (*(s32 (**)(s32, s32, s32, s32))BtlFadeStartSlot)(1, 0, -0x1000000, 120);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x50)++;
            M(s32, a0, 0x54) = 0;
        } else {
            M(s32, a0, 0x28) = M(s32, v8, 0x28);
            M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0xc0) = 1;
            M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
            M(Block12, a0, 140) = M(Block12, a0, 128);
            BtlUnitSetState(a0, 128);
            BtlSchedActFinish(*(s32 *)a0);
            SoundSetVolume(126, 255, 245);
            func_01823538(a0);
        }
        break;
    case 5:
        if (M(s32, a0, 0x4c) >= 129) {
            M(s32, a0, 0x28) = M(s32, v8, 0x28);
            M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            func_01823538(a0);
            *(s32 *)(*(s32 *)btlAbortStatusPtr) = 1;
            M(s32, a0, 0x50)++;
            M(s32, a0, 0x54) = 0;
        }
        break;
    }
}
