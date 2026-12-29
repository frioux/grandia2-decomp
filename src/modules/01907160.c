#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];
extern u8 btlActingUnitPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 BtlMod190MovePay(s32);
extern s32 BtlMod190MoveRelease(s32);
extern s32 BtlMod190MoveFinish(s32);
extern s32 func_01906D30(s32);
extern s32 func_01907078(s32);
extern s32 BtlMod190Unit4Attack1Draw();
extern s32 func_019082E8(s32);
extern s32 func_01908470(s32);
extern s32 func_01908808(s32);
extern s32 func_01908988(s32);
extern s32 BtlMod190CameraShot();
extern s32 BtlMod190CameraShot2();
extern s32 BtlMod190CameraShot3();

void func_01907160(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlMod190MovePay(a0))) return;
            CameraStart(0, 64, a0, BtlMod190CameraShot);
            M(s32, a0, 0x118) = BattleAlloc(64);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x24) = 0;
            M(s32, v4, 0x30) = 0;
            M(s32, v4, 0x3c) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTargetAt(a0, 32, 0x100);
            func_01906D30(a0);
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 3, 1.0f);
            } else if (!(M(s32, v4, 0x3c))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = M(s32, v8, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v8, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            if ((njSqrt((((M(f32, a0, 0x80) - M(f32, vC, 0x80)) * (M(f32, a0, 0x80) - M(f32, vC, 0x80))) + ((M(f32, a0, 0x88) - M(f32, vC, 0x88)) * (M(f32, a0, 0x88) - M(f32, vC, 0x88))))) < 8e+02f)) {
                M(s32, a0, 0x54) = 10;
                return;
            } else {
                M(s32, a0, 0x54) = 1;
            }
        case 1:
            v10 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)]);
            if (BtlUnitMoveToward(a0, (vC + 128), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 8e+02f, 0)) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        case 10:
            BtlUnitTurnToTargetAt(a0, 32, 0x100);
            BtlUnitMoveDir(a0, ((s32)((((double)(atan2f((M(f32, a0, 0x80) - M(f32, vC, 0x80)), (M(f32, a0, 0x88) - M(f32, vC, 0x88))))) * 65536.0) / 6.283184)), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 0);
            if (8e+02f <= njSqrt((((M(f32, a0, 0x80) - M(f32, vC, 0x80)) * (M(f32, a0, 0x80) - M(f32, vC, 0x80))) + ((M(f32, a0, 0x88) - M(f32, vC, 0x88)) * (M(f32, a0, 0x88) - M(f32, vC, 0x88)))))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x58) != *(s32 *)a0) {
                M(s32, a0, 0xa8) = ((s32)((((double)(atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
            }
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, a0, 0x3c) = 0;
                func_01908808(a0);
                M(s32, a0, 0x104) = BtlMod190Unit4Attack1Draw;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (!(M(s32, v4, 0x30))) {
                CameraStart(0, 32, a0, BtlMod190CameraShot2);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 3:
            if (M(s32, a0, 0x4c) >= 32) {
                M(f32, a0, 0x3c) = 0.5f;
                M(s32, a0, 0x54)++;
            }
            break;
        case 4:
            if (BtlMotionEventFind(a0, 3, 0)) {
                func_019082E8(a0);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 5:
            if (M(s32, a0, 0x4c) == 32) {
                CameraStart(0, 64, a0, BtlMod190CameraShot3);
            }
            if (BtlMotionEventFind(a0, 3, 0)) {
                v14 = *(s32 *)btlUnitsPtr;
                v10 = 1;
                while (((u32)v10 < 0x1000)) {
                    if (((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & v10)) {
                        BtlHitResolve(a0, v14, ((s32)((((double)(atan2f((M(f32, a0, 0x80) - M(f32, v14, 0x80)), (M(f32, a0, 0x88) - M(f32, v14, 0x88))))) * 65536.0) / 6.283184)));
                    }
                    v10 = (v10 << 1);
                    v14 = (v14 + 0x254);
                }
                M(s32, a0, 0x3c) = 0;
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 6:
            if (M(s32, a0, 0x4c) >= 201) {
                M(s32, v4, 0x24) = 3;
                M(s32, a0, 0x54)++;
            }
            break;
        case 7:
            if (!(M(s32, v4, 0x24))) {
                M(s32, a0, 0x104) = 0;
                CameraStart(1, 64, a0, 0);
                M(f32, a0, 0x3c) = 0.5f;
                M(s32, a0, 0x54)++;
            }
            break;
        case 8:
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                M(s32, a0, 0x28) = M(s32, v8, 0x28);
                M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 3:
        if (M(s32, a0, 0x4c) < 32) {
            BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
            BtlUnitsSetSpeed(a0, 3, 1.0f);
        } else {
            BtlUnitsSetSpeed(0, 7, 1.0f);
            M(s32, a0, 0x50)++;
            M(s32, a0, 0x54) = 0;
            M(s32, a0, 0x4c) = 0;
        }
        break;
    case 4:
        if (M(s32, a0, 0x4c) >= 4) {
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v20), 1);
                M(f32, a0, 0x8c) = v20[0];
                M(f32, a0, 0x94) = v20[1];
            }
            M(s32, a0, 0xc0) = 1;
            M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
            BtlMod190MoveFinish(a0);
            BtlMod190MoveRelease(a0);
            func_01907078(a0);
        }
        break;
    }
    func_01908470(a0);
    func_01908988(a0);
}
