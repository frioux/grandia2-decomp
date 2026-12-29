#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlActingUnitPtr[];
extern u8 btlAbortStatusPtr[];
extern s32 func_01A41C88(s32);
extern s32 func_01A42038(s32);
extern s32 func_01A42A18(s32);
extern s32 func_01A439B8(s32);
extern s32 BtlMod1A4StateDieDraw();
extern s32 BtlMod1A4CameraShot();
extern s32 BtlMod1A4CameraShot2();

void func_01A420F0(s32 a0) {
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
            M(s32, a0, 0x118) = BattleAlloc(0x860);
            v8 = M(s32, a0, 0x118);
            M(s32, v8, 0x24) = 0;
            v10 = (v8 + 84);
            vC = 0;
            while (vC < 64) {
                *(s32 *)v10 = 0;
                vC = (vC + 1);
                v10 = (v10 + 32);
            }
            BtlSchedActStart(a0);
            *(s32 *)(*(s32 *)btlActingUnitPtr) = *(s32 *)a0;
            M(s32, a0, 0x58) = 0;
            CameraStart(3, 0x100, a0, 0);
            SoundSetVolume(126, 128, 240);
            IpPanelSetMode(4, 18, 1);
            IpGaugeSetShown(0);
            M(s32, a0, 0x28) = M(s32, v4, 0x38);
            M(s32, a0, 0x2c) = M(s32, v4, 0x4c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x60);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            SePlay(21, (a0 + 128));
            M(s32, v8, 0x85c) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTargetAt(a0, 32, 0x200);
            func_01A41C88(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v4, 0x38)))) {
                M(s32, a0, 0x28) = M(s32, v4, 0x28);
                M(s32, a0, 0x2c) = M(s32, v4, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (!((M(s32, a0, 0x4c) < 201) || M(s32, v8, 0x85c))) {
                CameraStart(0, 80, a0, BtlMod1A4CameraShot);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x28) = *(s32 *)v8;
                M(s32, a0, 0x2c) = 0;
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x4);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) < 33) {
                if (M(s32, a0, 0x4c) < 32) {
                    BtlUnitsSetSpeed(a0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                    BtlUnitsSetSpeed(a0, 1, 1.0f);
                } else {
                    BtlUnitsSetSpeed(a0, 7, 0.0f);
                    BtlUnitsSetSpeed(a0, 1, 1.0f);
                }
            }
            if (BtlMotionEventFind(a0, 3, 0)) {
                SePlay(0x74a, 0);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 3:
            if (M(s32, a0, 0x4c) >= 0x100) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x108) = 0;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) == 100) {
                CameraStart(0, 128, a0, BtlMod1A4CameraShot2);
                M(s32, v8, 0x24) = 1;
                M(s32, a0, 0x104) = BtlMod1A4StateDieDraw;
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) == 0x172) {
                SePlay(0x748, 0);
            } else if (M(s32, a0, 0x4c) == 0x1e0) {
                SePlay(0x749, 0);
            }
            if (!(M(s32, v8, 0x24))) {
                CameraStart(7, 0, 0, 0);
                BtlUnitsSetSpeed(a0, 7, 1.0f);
                BtlUnitsSetSpeed(a0, 1, 0.0f);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            if (M(s32, a0, 0x4c) == 172) {
                BtlFadeStart(1, 0xffc0c0c0, -0x1000000, 160);
            } else if (M(s32, a0, 0x4c) == 0x154) {
                BtlUnitSetState(a0, 1);
                func_01A42038(a0);
                *(s32 *)(*(s32 *)btlAbortStatusPtr) = 1;
                return;
            }
            break;
        }
        break;
    }
    if (M(s32, v8, 0x24) > 0) {
        func_01A42A18(a0);
        func_01A439B8(a0);
    }
}
