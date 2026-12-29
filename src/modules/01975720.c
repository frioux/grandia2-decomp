#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_019780A0[];
extern u8 D_019780F0[];
extern s32 func_01975398(s32);
extern s32 func_01975658(s32);
extern s32 BtlMod197MovieCallback();

void func_01975720(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[256];
    f32 v420;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlEnemyMoveBegin(a0))) return;
            *(s32 *)D_019780F0 = a0;
            M(s32, a0, 0x118) = BattleAlloc(24);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x14) = 1;
            M(s32, a0, 0x54)++;
        case 1:
            func_01975398(a0);
            if (!(M(s32, v4, 0x14))) {
                BtlMovieInit();
                BtlCamMotionStart(M(s32, v4, 0x4), M(s32, v4, 0x8), 64);
                M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.25f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 2e+03f;
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = 0x8000;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = 0;
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) == 8) {
                BtlMoviePlay(D_019780A0, 4);
                movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), BtlMod197MovieCallback, *(s32 *)(*(s32 *)btlMoviePlayerPtr));
                M(s32, a0, 0x54)++;
            } else if (M(s32, a0, 0x4c) >= 16) {
                v10 = ((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr));
                if (v10 == 2) {
                    M(s32, a0, 0x4c) = 0;
                    M(s32, a0, 0x54)++;
                }
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) >= 100) {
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
                v10 = 0;
                while (v10 < 8) {
                    v20[v10] = 0;
                    v10 = (v10 + 1);
                }
                v10 = 8;
                while (v10 < 16) {
                    v20[v10] = (((f32)(v10 - 8)) / 8.0f);
                    v10 = (v10 + 1);
                }
                v10 = 16;
                while (v10 < 0x100) {
                    v20[v10] = 1.0f;
                    v10 = (v10 + 1);
                }
                func_00256A78(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, ((u8 *)v20));
                movSetVisible(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            break;
        case 1:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 2:
            if (M(s32, a0, 0x4c) == 1) {
                BtlCamMotionStart(M(s32, v4, 0xc), M(s32, v4, 0x10), 0);
                M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.25f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, vC, 0x80);
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 1.4e+02f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, vC, 0x88);
                M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 8e+02f;
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = 0x8000;
            } else if (M(s32, a0, 0x4c) == 2) {
                BtlUnitsSetSpeed(a0, 2, 1.0f);
                BtlUnitsSetSpeed(a0, 5, 0.0f);
            }
            break;
        case 3:
            M(s32, a0, 0x4c) = 0;
            BtlHitResolve(a0, vC, M(s32, vC, 0xa8));
            M(s32, a0, 0x54)++;
        case 4:
            if (*(s32 *)(*(s32 *)btlMoviePlayerPtr)) {
                v420 = (1.0f - (((f32)(M(s32, a0, 0x4c))) / 6e+01f));
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, v420, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, v420, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, v420, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, v420, 1.0f, 1.0f, 1.0f);
            }
            if (M(s32, a0, 0x4c) >= 60) {
                M(s32, a0, 0x28) = M(s32, v8, 0x28);
                M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                BtlMovieExit();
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
                BtlUnitsSetSpeed(a0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                BtlUnitsSetSpeed(a0, 2, 1.0f);
            } else {
                CameraStart(1, 64, 0, 0);
                BtlUnitsSetSpeed(a0, 7, 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 4:
        if (M(s32, a0, 0x4c) >= 4) {
            BtlEnemyStartRecovery(a0);
            func_01975658(a0);
        }
        break;
    }
}
