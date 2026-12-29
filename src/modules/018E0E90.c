#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

typedef struct { s32 w[13]; } Block52;

extern u8 btlUnitsPtr[];
extern u8 btlEnemiesLeftPtr[];
extern u8 btlActingUnitPtr[];
extern u8 btlRewardPtr[];
extern s32 BtlMod18EStateDieInit(s32);
extern s32 BtlMod18EStateDieFree(s32);
extern s32 BtlMod18EDrawExtra();

void func_018E0E90(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x120);
    v8 = M(s32, a0, 0x118);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x4c) = 0;
            if (M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x134) <= 0) {
                M(s32, a0, 0x50) = 2;
                return;
            }
            M(s32, a0, 0x118) = BattleAlloc(84);
            v8 = M(s32, a0, 0x118);
            SePlay(21, (a0 + 128));
            BtlSchedActStart(a0);
            CameraStart(2, 64, a0, 0);
            M(s32, a0, 0x54)++;
        case 1:
            BtlMod18EStateDieInit(a0);
            if (!((M(s32, a0, 0x4c) < 33) || M(s32, v8, 0x50))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            BtlEnemyDrop(((M(s32, a0, 0x250)) & 0xffff), (a0 + 128));
            if ((((M(s32, a0, 0x250)) & 0xffff) < 3)) {
                M(s32, *(s32 *)btlRewardPtr, 0x4) = ((M(s32, *(s32 *)btlRewardPtr, 0x4)) + (M(s32, v4, 0xb8)));
            }
            M(s32, a0, 0x250) = 0;
            *(s32 *)(*(s32 *)btlRewardPtr) = ((*(s32 *)(*(s32 *)btlRewardPtr)) + (M(s32, v4, 0xac)));
            M(s32, *(s32 *)btlRewardPtr, 0x8) = ((M(s32, *(s32 *)btlRewardPtr, 0x8)) + (M(s32, v4, 0xb0)));
            M(s32, *(s32 *)btlRewardPtr, 0xc) = ((M(s32, *(s32 *)btlRewardPtr, 0xc)) + (M(s32, v4, 0xb4)));
            vC = 107;
            *(Block52 *)v8 = *(Block52 *)(ModelNodeGet(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), ((u8 *)&vC)));
            M(s32, v8, 0x30) = 0;
            ModelToggleNodeHidden(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 107);
            M(Block12, v8, 52) = *(Block12 *)(UnitPartPosition(4, 107));
            M(f32, v8, 0x40) = (M(f32, v8, 0x34) - M(f32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x80));
            M(f32, v8, 0x48) = (M(f32, v8, 0x3c) - M(f32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x88));
            M(s32, v8, 0x44) = 0;
            njUnitVector((v8 + 64));
            M(f32, v8, 0x40) = (M(f32, v8, 0x40) * 2.0f);
            M(f32, v8, 0x48) = (M(f32, v8, 0x48) * 2.0f);
            M(f32, v8, 0x44) = 15.0f;
            M(s32, v8, 0x18) = M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0xa8);
            M(f32, v8, 0x4c) = 1.0f;
            M(s32, a0, 0x100) = BtlMod18EDrawExtra;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (!((M(s32, a0, 0x4c) < 17) || !(0.0f < M(f32, v8, 0x4c)))) {
                M(f32, v8, 0x4c) = (M(f32, v8, 0x4c) - 0.015625f);
                if (M(f32, v8, 0x4c) <= 0.0f) {
                    M(s32, a0, 0x100) = 0;
                    M(s32, a0, 0x4c) = 0;
                    M(s32, a0, 0x54)++;
                }
            }
            if (M(s32, a0, 0x4c) == 32) {
                BtlSchedActFinish(*(s32 *)a0);
            }
            M(f32, v8, 0x34) = (M(f32, v8, 0x34) + M(f32, v8, 0x40));
            M(f32, v8, 0x38) = (M(f32, v8, 0x38) + M(f32, v8, 0x44));
            M(f32, v8, 0x3c) = (M(f32, v8, 0x3c) + M(f32, v8, 0x48));
            M(f32, v8, 0x44) = (M(f32, v8, 0x44) - 0.5f);
            if (!(!(M(f32, v8, 0x44) < 0.0f) || !(M(f32, v8, 0x38) <= 6e+01f))) {
                M(f32, v8, 0x44) = (M(f32, v8, 0x44) * -0.4f);
                M(f32, v8, 0x40) = (M(f32, v8, 0x40) * 0.6f);
                M(f32, v8, 0x48) = (M(f32, v8, 0x48) * 0.6f);
                if (M(f32, v8, 0x44) < 2.0f) {
                    M(f32, v8, 0x40) = M(f32, v8, 0x44) = M(f32, v8, 0x48) = 0.0f;
                }
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) >= 4) {
                if (!((*(s32 *)(*(s32 *)btlEnemiesLeftPtr) <= 0) || (*(s32 *)(*(s32 *)btlActingUnitPtr) != 12))) {
                    CameraStart(1, 128, 0, 0);
                }
                BtlUnitSetState(a0, 1);
                BtlMod18EStateDieFree(a0);
                return;
            }
            break;
        }
        break;
    case 2:
        if (M(s32, a0, 0x4c) >= 32) {
            BtlEnemyDrop(((M(s32, a0, 0x250)) & 0xffff), (a0 + 128));
            if ((((M(s32, a0, 0x250)) & 0xffff) < 3)) {
                M(s32, *(s32 *)btlRewardPtr, 0x4) = ((M(s32, *(s32 *)btlRewardPtr, 0x4)) + (M(s32, v4, 0xb8)));
            }
            M(s32, a0, 0x250) = 0;
            *(s32 *)(*(s32 *)btlRewardPtr) = ((*(s32 *)(*(s32 *)btlRewardPtr)) + (M(s32, v4, 0xac)));
            M(s32, *(s32 *)btlRewardPtr, 0x8) = ((M(s32, *(s32 *)btlRewardPtr, 0x8)) + (M(s32, v4, 0xb0)));
            M(s32, *(s32 *)btlRewardPtr, 0xc) = ((M(s32, *(s32 *)btlRewardPtr, 0xc)) + (M(s32, v4, 0xb4)));
            BtlUnitSetState(a0, 1);
        }
        break;
    }
}
