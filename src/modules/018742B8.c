#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 btlFlareStrengthPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_01882E20[];
extern u8 D_01882FE0[];
extern s32 BtlMod187MovePay(s32);
extern s32 BtlMod187MoveRelease(s32);
extern s32 BtlMod187MoveFinish(s32);
extern s32 func_01873E38(s32);
extern s32 func_018741A8(s32);
extern s32 BtlMod187MovieCallback();

void func_018742B8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    f32 v10[256];
    v4 = M(s32, a0, 0x118);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlMod187MovePay(a0))) return;
            *(s32 *)D_01882FE0 = a0;
            M(s32, a0, 0x118) = BattleAlloc(40);
            v4 = M(s32, a0, 0x118);
            M(s32, a0, 0x4c) = 0;
            M(s32, v4, 0x24) = 1;
            M(s32, a0, 0x54)++;
        case 1:
            func_01873E38(a0);
            BtlUnitTurnToTargetAt(a0, 32, 0x100);
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 1, 1.0f);
                *(f32 *)(*(s32 *)btlFlareStrengthPtr) = (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f));
            } else if (!(M(s32, v4, 0x24))) {
                BtlCamMotionStart(M(s32, v4, 0x8), M(s32, v4, 0xc), 64);
                M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.25f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, a0, 0x80);
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 3.5e+02f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, a0, 0x88);
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = ((M(s32, a0, 0xa8)) + 0x8000);
                M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 7e+02f;
                BtlMovieInit();
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x4c) == 50) {
                M(s32, a0, 0x28) = *(s32 *)v4;
                M(s32, a0, 0x2c) = 0;
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
                BtlMoviePlay(D_01882E20, 4);
                movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), BtlMod187MovieCallback, *(s32 *)(*(s32 *)btlMoviePlayerPtr));
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            v8 = ((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr));
            if (v8 == 2) {
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (M(f32, a0, 0x40) < M(f32, a0, 0x44)) {
                ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
                movSetBrightness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 255);
                movSetDarkness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
                movSetPosition(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0.0f, 0.0f);
                movSetSize(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 6.4e+02f, 4.8e+02f);
                movSetDepth(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, 1.0f, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, 1.0f, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, 1.0f, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, 1.0f, 1.0f, 1.0f, 1.0f);
                movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 4);
                v8 = 0;
                while (v8 < 8) {
                    v10[v8] = 0;
                    v8 = (v8 + 1);
                }
                v8 = 8;
                while (v8 < 16) {
                    v10[v8] = (((f32)(v8 - 8)) / 8.0f);
                    v8 = (v8 + 1);
                }
                v8 = 16;
                while (v8 < 0x100) {
                    v10[v8] = 1.0f;
                    v8 = (v8 + 1);
                }
                func_00256A78(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, ((u8 *)v10));
                movSetVisible(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
            break;
        case 1:
            break;
        case 2:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 3:
            if (M(s32, a0, 0x4c) == 1) {
                BtlCamMotionStart(M(s32, v4, 0x10), M(s32, v4, 0x14), 0);
                M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 1.2e+03f;
            } else if (M(s32, a0, 0x4c) == 2) {
                movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2);
                BtlUnitsSetSpeed(a0, 7, 0.0f);
                BtlUnitsSetSpeed(a0, 2, 1.0f);
                v8 = 0;
                while (v8 < 12) {
                    (((struct { s32 h[12]; } *)v10)->h[v8]) = M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v8]), 0x134);
                    v8 = (v8 + 1);
                }
                BtlUnitHitAreaTargets(a0, 0);
                M(s32, v4, 0x20) = 0;
                v8 = 0;
                while (v8 < 12) {
                    if ((((struct { s32 h[12]; } *)v10)->h[v8]) >= M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v8]), 0x134)) {
                        M(s32, v4, 0x20) = ((M(s32, v4, 0x20)) + (((((struct { s32 h[12]; } *)v10)->h[v8])) - (M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v8]), 0x134))));
                    } else {
                        M(s32, v4, 0x20) = ((M(s32, v4, 0x20)) + ((((struct { s32 h[12]; } *)v10)->h[v8])));
                    }
                    v8 = (v8 + 1);
                }
            }
            break;
        case 4:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 5:
            M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
            if (M(s32, a0, 0x4c) == 1) {
                BtlCamMotionStart(M(s32, v4, 0x18), M(s32, v4, 0x1c), 0);
                M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.1725f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, a0, 0x80);
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = ((M(f32, UnitPartPosition(*(s32 *)a0, 1), 0x4) - 1.5e+02f) + 1e+03f);
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, a0, 0x88);
                M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 7e+02f;
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = ((M(s32, a0, 0xa8)) + 0x8000);
            } else if (M(s32, a0, 0x4c) == 2) {
                BtlUnitsSetSpeed(a0, 7, 0.0f);
                BtlUnitsSetSpeed(a0, 1, 1.0f);
                EnvSkySetColor(0.0f, 0.0f, 0.0f);
            }
            break;
        case 6:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 7:
            if (M(s32, a0, 0x4c) < 87) {
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = ((M(f32, UnitPartPosition(*(s32 *)a0, 1), 0x4) - 1.5e+02f) + ((1.0f - (((f32)(M(s32, a0, 0x4c))) / 86.0f)) * 1e+03f));
            } else if (M(s32, a0, 0x4c) == 128) {
                BtlMotionSetTime(a0, (M(f32, a0, 0x44) + 0.5f));
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
            }
            if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
                (*(void (**)(void))BtlMovieExitSlot)();
                if (M(s32, v4, 0x20) >= 0x3e8) {
                    FxHitSpawn(2, *(s32 *)a0, UnitPartPosition(*(s32 *)a0, 1), (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff));
                } else {
                    FxHitSpawn(4, *(s32 *)a0, UnitPartPosition(*(s32 *)a0, 1), (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff));
                }
                if (M(s32, v4, 0x20) > 0) {
                    BtlUnitChangeHp(a0, (-(M(s32, v4, 0x20))), 1);
                }
                EnvSkySetColor(1.0f, 1.0f, 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) < 32) {
                BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                BtlUnitsSetSpeed(a0, 1, 1.0f);
                *(f32 *)(*(s32 *)btlFlareStrengthPtr) = (((f32)(M(s32, a0, 0x4c))) / 32.0f);
            } else {
                CameraStart(1, 64, 0, 0);
                BtlUnitsSetSpeed(0, 7, 1.0f);
                *(f32 *)(*(s32 *)btlFlareStrengthPtr) = 1.0f;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 4:
        if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
            v8 = M(s32, a0, 0x120);
            M(s32, a0, 0x28) = M(s32, v8, 0x28);
            M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0xc0) = 1;
            M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
            BtlMod187MoveFinish(a0);
            BtlMod187MoveRelease(a0);
            func_018741A8(a0);
            break;
        }
        break;
    }
}
