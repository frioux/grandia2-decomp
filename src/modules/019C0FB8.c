#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlEnemiesLeftPtr[];
extern u8 btlActingUnitPtr[];
extern u8 btlRewardPtr[];
extern s32 BtlMod19CStateDieInit(s32);
extern s32 BtlMod19CStateDieFree(s32);

void func_019C0FB8(s32 a0) {
    s32 v4;
    s32 v8;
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
            M(s32, a0, 0x118) = BattleAlloc(4);
            v8 = M(s32, a0, 0x118);
            SePlay(21, (a0 + 128));
            BtlSchedActStart(a0);
            CameraStart(2, 64, a0, 0);
            M(s32, a0, 0x54)++;
        case 1:
            BtlMod19CStateDieInit(a0);
            if (!((M(s32, a0, 0x4c) < 33) || *(s32 *)v8)) {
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
            ModelToggleNodeHidden(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 198);
            ModelToggleNodeHidden(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 207);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) >= 33) {
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            } else if (M(s32, a0, 0x4c) == 32) {
                BtlSchedActFinish(*(s32 *)a0);
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) >= 4) {
                if (!((*(s32 *)(*(s32 *)btlEnemiesLeftPtr) <= 0) || (*(s32 *)(*(s32 *)btlActingUnitPtr) != 12))) {
                    CameraStart(1, 128, 0, 0);
                }
                BtlUnitSetState(a0, 1);
                BtlMod19CStateDieFree(a0);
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
