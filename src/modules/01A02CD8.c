#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 btlFlareStrengthPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_01A07B00[];
extern u8 D_01A07B68[];
extern s32 BtlMod19FMovePay(s32);
extern s32 BtlMod19FMoveRelease(s32);
extern s32 BtlMod19FMoveFinish(s32);
extern s32 func_01A02918(s32);
extern s32 func_01A02BF8(s32);
extern s32 BtlMod19FMovieCallback3();

void func_01A02CD8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[256];
    v4 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[*(s32 *)(M(s32, a0, 0x11c))]);
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v4, 0x58)]);
    vC = M(s32, a0, 0x118);
    M(Block12, v4, 140) = M(Block12, v4, 128);
    M(Block12, v4, 128) = M(Block12, a0, 128);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlMod19FMovePay(a0))) break;
            *(s32 *)D_01A07B68 = a0;
            M(s32, a0, 0x118) = BattleAlloc(28);
            vC = M(s32, a0, 0x118);
            M(s32, a0, 0x4c) = 0;
            M(s32, vC, 0x18) = 1;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTargetAt(v4, 32, 0x100);
            M(s32, a0, 0xa8) = M(s32, v4, 0xa8);
            func_01A02918(a0);
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(a0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(v4, 1, 1.0f);
                *(f32 *)(*(s32 *)btlFlareStrengthPtr) = (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f));
            } else if (!(M(s32, vC, 0x18))) {
                BtlCamMotionStart(M(s32, vC, 0x8), M(s32, vC, 0xc), 64);
                M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.25f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, a0, 0x80);
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 5e+01f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, a0, 0x88);
                M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 7e+02f;
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = ((M(s32, a0, 0xa8)) + 0x8000);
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
                M(s32, a0, 0x28) = *(s32 *)vC;
                M(s32, a0, 0x2c) = 0;
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, vC, 0x4);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
                BtlMoviePlay(D_01A07B00, 4);
                movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), BtlMod19FMovieCallback3, *(s32 *)(*(s32 *)btlMoviePlayerPtr));
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            v10 = ((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr));
            if (v10 == 2) {
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) >= 32) {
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
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x4c) < 4) {
                M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
            } else if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
                BtlMovieExit();
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            v10 = M(s32, a0, 0x120);
            M(s32, a0, 0x28) = M(s32, v10, 0x28);
            M(s32, a0, 0x2c) = M(s32, v10, 0x3c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v10, 0x50);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 2:
            if (M(s32, a0, 0x4c) == 1) {
                BtlCamMotionStart(M(s32, vC, 0x10), M(s32, vC, 0x14), 0);
                M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.25f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v4, 0x58)]), 0x80);
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 2e+01f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v4, 0x58)]), 0x88);
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = ((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v4, 0x58)]), 0xa8)) + 0x8000);
                M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 4e+02f;
            } else if (M(s32, a0, 0x4c) == 2) {
                IpPanelSetMode(4, 16, 1);
                IpGaugeSetShown(1);
                BtlUnitsSetSpeed(0, 7, 0.0f);
                BtlUnitsSetSpeed(v4, 2, 1.0f);
            } else if (M(s32, a0, 0x4c) >= 65) {
                BtlUnitHitAreaTargets(v4, 0);
                CameraStart(1, 64, 0, 0);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            if (M(s32, a0, 0x4c) < 32) {
                BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                BtlUnitsSetSpeed(v4, 2, 1.0f);
                *(f32 *)(*(s32 *)btlFlareStrengthPtr) = (((f32)(M(s32, a0, 0x4c))) / 32.0f);
            } else {
                BtlUnitsSetSpeed(0, 7, 1.0f);
                *(f32 *)(*(s32 *)btlFlareStrengthPtr) = 1.0f;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 3:
        if (M(s32, a0, 0x4c) >= 4) {
            v10 = M(s32, v4, 0x120);
            M(s32, v4, 0xc0) = 1;
            M(f32, v4, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v10)->e[M(s32, v4, 0x74)].a)) * 0.0001f);
            BtlMod19FMoveFinish(a0);
            BtlMod19FMoveRelease(a0);
            func_01A02BF8(a0);
        }
        break;
    }
    M(Block12, v4, 128) = M(Block12, v4, 140);
}
