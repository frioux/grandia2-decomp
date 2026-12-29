#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];
extern u8 btlActingUnitPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_01120138(s32);
extern s32 func_011201F0(s32);
extern s32 func_01120E08(s32, s32);
extern s32 BtlMod112Move1Draw();
extern s32 BtlMod112CameraShot();

void BtlMod112Move1Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    f32 v20[4];
    v4 = M(s32, a0, 0x120);
    v8 = M(s32, a0, 0x118);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlEnemyMoveBegin(a0))) {
                return;
            } else {
                M(s32, a0, 0x118) = BattleAlloc(0x14e0);
                v8 = M(s32, a0, 0x118);
                M(s32, v8, 0xd4) = 1;
                M(f32, v8, 0xd8) = ((f32)(((struct { u8 pad[0x100]; struct { s16 a; u8 p[58]; } e[1]; } *)v4)->e[M(s32, a0, 0x74)].a));
                M(s32, v8, 0xdc) = *(s32 *)(*(s32 *)btlUnitMaskPtr);
                v10 = (v8 + 224);
                v14 = (v8 + 0x14e0);
                while (((u32)v10 < v14)) {
                    M(s32, v10, 0x20) = 0;
                    v10 = (v10 + 40);
                }
                v18 = *(s32 *)btlUnitsPtr;
                v1C = *(s32 *)(*(s32 *)btlUnitMaskPtr);
                while (v1C) {
                    if (v1C & 1) {
                        M(f32, v18, 0x108) = -1.0f;
                    }
                    v1C = ((u32)v1C >> 1);
                    v18 = (v18 + 0x254);
                }
                CameraStart(0, 128, a0, BtlMod112CameraShot);
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            func_011201F0(a0);
            if (!(M(s32, v8, 0xd4))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = M(s32, v4, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v4, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlUnitMoveToward(a0, (vC + 128), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 3.5e+02f, 0)) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = *(s32 *)v8;
            M(s32, a0, 0x2c) = M(s32, v8, 0x4);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x8);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x104) = BtlMod112Move1Draw;
            M(s32, a0, 0x54)++;
        case 1:
        case 2:
            if (BtlMotionEventFind(a0, 3, 0)) {
                if (M(s32, a0, 0x54) == 1) {
                    SePlayHeld(0x57a, 0);
                }
                M(s32, v8, 0xd4)++;
                M(s32, a0, 0x54)++;
            }
            func_01120E08(a0, v8);
            break;
        case 3:
            func_01120E08(a0, v8);
            break;
        case 4:
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                M(s32, a0, 0x28) = M(s32, v4, 0x28);
                M(s32, a0, 0x2c) = M(s32, v4, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 5:
            if (M(s32, a0, 0x4c) == 32) {
                M(s32, a0, 0x104) = 0;
                CameraStart(1, 64, 0, 0);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        if (M(s32, a0, 0x4c) >= 4) {
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v20), 1);
                M(f32, a0, 0x8c) = v20[0];
                M(f32, a0, 0x94) = v20[1];
            }
            BtlEnemyStartRecovery(a0);
            func_01120138(a0);
        }
        break;
    }
}
