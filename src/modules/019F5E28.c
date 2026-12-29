#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlActingUnitPtr[];
extern u8 btlAbortStatusPtr[];
extern s32 func_019F5AA8(s32);
extern s32 func_019F5DA0(s32);
extern s32 func_019F6438(s32);
extern s32 func_019F73D8(s32);
extern s32 BtlMod19FStateDieDraw();
extern s32 BtlMod19FCameraShot2();

void func_019F5E28(s32 a0) {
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
            func_019F5AA8(a0);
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
            M(s32, v8, 0x1c) = 1;
            M(s32, a0, 0x104) = BtlMod19FStateDieDraw;
            M(s32, a0, 0x108) = 0;
            CameraStart(0, 128, a0, BtlMod19FCameraShot2);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) < 32) {
                BtlUnitsSetSpeed(a0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 1, 1.0f);
            } else {
                BtlUnitsSetSpeed(a0, 7, 0.0f);
                BtlUnitsSetSpeed(a0, 1, 1.0f);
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
                BtlFadeStart(1, 0xffc0c0c0, -0x1000000, 96);
            } else if (M(s32, a0, 0x4c) == 200) {
                BtlUnitSetState(a0, 1);
                func_019F5DA0(a0);
                *(s32 *)(*(s32 *)btlAbortStatusPtr) = 1;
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
        func_019F6438(a0);
        func_019F73D8(a0);
    }
}
