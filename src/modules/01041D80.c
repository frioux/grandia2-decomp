#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlMenuTexListPtr[];
extern u8 btlReadBufferPtr[];
extern s32 func_01041930(s32);
extern s32 func_01041CB0(s32);
extern s32 BtlMod103Move166Draw();
extern s32 func_01042F80(s32);
extern s32 func_01043228(s32);
extern s32 func_01043380(s32);
extern s32 func_010434F0(s32);
extern s32 FxMod103Spawn(s32);
extern s32 func_01043C10(s32);
extern s32 BtlMod103CameraShot8();
extern s32 BtlMod103CameraShot9();
extern s32 BtlMod103CameraShot10();

void BtlMod103Move166Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x118) = BattleAlloc(0xf50);
            v4 = M(s32, a0, 0x118);
            v10 = (v4 + 44);
            vC = 0;
            while (vC < 4) {
                *(s32 *)v10 = 0;
                vC = (vC + 1);
                v10 = (v10 + 32);
            }
            vC = (v4 + 172);
            v10 = 0;
            while (v10 < 4) {
                *(s32 *)vC = 0;
                v10 = (v10 + 1);
                vC = (vC + 40);
            }
            v10 = (v4 + 0x14c);
            vC = 0;
            while (vC < 64) {
                *(s32 *)v10 = 0;
                vC = (vC + 1);
                v10 = (v10 + 56);
            }
            M(s32, a0, 0x28) = M(s32, v8, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x78);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, v4, 0xf4c) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_01041930(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 1, 1.0f);
            } else if (!(M(s32, v4, 0xf4c) || (M(s32, a0, 0x28) != M(s32, v8, 0x44)))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            IpPanelSetMode(12, 0, 1);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) == 8) {
                (*(s32 (**)(s32, s32, u32, s32))BtlFadeStartSlot)(1, 0xc0c0c0, 0xffc0c0c0, 24);
            } else if (M(s32, a0, 0x4c) == 32) {
                njSetTexture(*(s32 *)(*(s32 *)btlMenuTexListPtr));
                njReLoadTextureNum(((*(s32 *)a0) + 4), ((PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2)) + 32), 0x40000000, 0);
                IpPanelSetMode(12, 0, 2);
                BtlFadeStart(1, 0xffc0c0c0, 0xc0c0c0, 96);
                SePlayHeld(0xb5e, 0);
                CameraStart(0, 0, a0, BtlMod103CameraShot8);
                BtlCamShakeStart(64, 0.0f, 2.0f, 0.0f, 1.0f, 0);
                M(s32, a0, 0x28) = *(s32 *)v4;
                M(s32, a0, 0x2c) = 0;
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
                M(s32, a0, 0x104) = BtlMod103Move166Draw;
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) == 1) {
                CameraStart(0, 104, a0, BtlMod103CameraShot9);
            } else if (M(s32, a0, 0x4c) == 114) {
                SePlayHeld(0xb63, 0);
            } else if (M(s32, a0, 0x4c) == 160) {
                BtlCamShakeStart(24, 1.4e+02f, 0.0f, 6e+01f, 0.0f, 1);
                SePlayHeld(0xb60, 0);
                SePlayHeld(0xb61, 0);
                SePlayHeld(0xb62, 0);
            } else if (M(s32, a0, 0x4c) == 176) {
                CameraStart(0, 0, a0, BtlMod103CameraShot10);
                SePlayHeld(0xb5f, 0);
                func_01042F80(a0);
                func_01043380(a0);
            } else if (M(s32, a0, 0x4c) == 0x140) {
                M(s32, a0, 0x104) = 0;
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            if (M(s32, a0, 0x4c) < 160) {
                if (((((f32)(syRand())) / 32768.0f) <= (((f32)(M(s32, a0, 0x4c))) / 9.6e+02f))) {
                    FxMod103Spawn(a0);
                }
            } else {
                FxMod103Spawn(a0);
            }
            break;
        }
        break;
    case 2:
        if (M(s32, a0, 0x4c) == 3) {
            CameraStart(7, 0, 0, 0);
        } else if (M(s32, a0, 0x4c) >= 3) {
            CameraStart(1, 0, 0, 0);
            BtlUnitsSetSpeed(0, 7, 1.0f);
            M(s32, a0, 0x28) = M(s32, v8, 0x38);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(Block12, a0, 140) = M(Block12, a0, 128);
            BtlUnitSetState(a0, 128);
            func_01041CB0(a0);
        }
        return;
    }
    func_01043228(a0);
    func_010434F0(a0);
    func_01043C10(a0);
}
