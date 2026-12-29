#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlEnemiesLeftPtr[];
extern u8 btlActingUnitPtr[];
extern u8 btlRewardPtr[];
extern s32 func_01935F10(s32);
extern s32 func_01936208(s32);
extern s32 func_01936A00(s32);
extern s32 func_019379A0(s32);
extern s32 BtlMod193StateDieDraw();
extern s32 BtlMod193CameraShot();

void func_01936290(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = M(s32, a0, 0x120);
    v8 = M(s32, a0, 0x118);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x118) = BattleAlloc(0x858);
            v8 = M(s32, a0, 0x118);
            M(s32, v8, 0x1c) = 0;
            v10 = (v8 + 76);
            vC = 0;
            while (vC < 64) {
                *(s32 *)v10 = 0;
                vC = (vC + 1);
                v10 = (v10 + 32);
            }
            SePlay(21, (a0 + 128));
            BtlSchedActStart(a0);
            *(s32 *)(*(s32 *)btlActingUnitPtr) = *(s32 *)a0;
            CameraStart(2, 64, a0, 0);
            SoundSetVolume(126, 128, 240);
            IpGaugeSetShown(0);
            M(s32, a0, 0x28) = M(s32, v4, 0x38);
            M(s32, a0, 0x2c) = M(s32, v4, 0x4c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x60);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, v8, 0x854) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            func_01935F10(a0);
            if (!((M(s32, a0, 0x4c) < 33) || M(s32, v8, 0x854))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            SePlay(0x713, 0);
            BtlEnemyDrop(((M(s32, a0, 0x250)) & 0xffff), (a0 + 128));
            if ((((M(s32, a0, 0x250)) & 0xffff) < 3)) {
                M(s32, *(s32 *)btlRewardPtr, 0x4) = ((M(s32, *(s32 *)btlRewardPtr, 0x4)) + (M(s32, v4, 0xb8)));
            }
            M(s32, a0, 0x250) = 0;
            *(s32 *)(*(s32 *)btlRewardPtr) = ((*(s32 *)(*(s32 *)btlRewardPtr)) + (M(s32, v4, 0xac)));
            M(s32, *(s32 *)btlRewardPtr, 0x8) = ((M(s32, *(s32 *)btlRewardPtr, 0x8)) + (M(s32, v4, 0xb0)));
            M(s32, *(s32 *)btlRewardPtr, 0xc) = ((M(s32, *(s32 *)btlRewardPtr, 0xc)) + (M(s32, v4, 0xb4)));
            M(s32, a0, 0x108) = 0;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) < 33) {
                if (M(s32, a0, 0x4c) < 32) {
                    BtlUnitsSetSpeed(a0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                    BtlUnitsSetSpeed(a0, 1, 1.0f);
                } else {
                    BtlUnitsSetSpeed(a0, 7, 0.0f);
                    BtlUnitsSetSpeed(a0, 1, 1.0f);
                }
            } else if (M(s32, a0, 0x4c) == 100) {
                CameraStart(0, 128, a0, BtlMod193CameraShot);
                M(s32, v8, 0x1c) = 1;
                M(s32, a0, 0x104) = BtlMod193StateDieDraw;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (!(M(s32, v8, 0x1c))) {
                CameraStart(7, 0, 0, 0);
                BtlUnitsSetSpeed(a0, 7, 1.0f);
                BtlUnitsSetSpeed(a0, 1, 0.0f);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            if (M(s32, a0, 0x4c) == 96) {
                BtlFadeStart(1, 0xffc0c0c0, 0xc0c0c0, 128);
                if (!((*(s32 *)(*(s32 *)btlEnemiesLeftPtr) <= 0) || (*(s32 *)(*(s32 *)btlActingUnitPtr) != 12))) {
                    CameraStart(1, 128, 0, 0);
                }
                BtlUnitSetState(a0, 1);
                func_01936208(a0);
                BtlSchedActFinish(*(s32 *)a0);
                return;
            }
            break;
        }
        break;
    }
    if (BtlMotionEventFind(a0, 2, 0)) {
        M(s32, a0, 0x3c) = 0;
    }
    if (M(s32, v8, 0x1c) > 0) {
        func_01936A00(a0);
        func_019379A0(a0);
    }
}
