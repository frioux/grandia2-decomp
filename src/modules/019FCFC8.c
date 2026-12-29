#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_01A07A60[];
extern u8 D_01A07B60[];
extern s32 BtlMod19FMovePay(s32);
extern s32 BtlMod19FMoveRelease(s32);
extern s32 BtlMod19FMoveFinish(s32);
extern s32 func_019FCCB8(s32);
extern s32 func_019FCF18(s32);
extern s32 BtlMod19FMovieCallback();
extern s32 BtlMod19FCameraShot11();

void func_019FCFC8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlMod19FMovePay(a0))) return;
            *(s32 *)D_01A07B60 = a0;
            CameraStart(0, 64, a0, BtlMod19FCameraShot11);
            M(s32, a0, 0x118) = BattleAlloc(44);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x28) = 1;
            M(s32, a0, 0x54)++;
        case 1:
            func_019FCCB8(a0);
            if (!(M(s32, v4, 0x28))) {
                BtlMovieInit();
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
            if (M(s32, a0, 0x4c) == 8) {
                BtlMoviePlay(D_01A07A60, 2);
                movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), BtlMod19FMovieCallback, *(s32 *)(*(s32 *)btlMoviePlayerPtr));
                M(s32, a0, 0x54)++;
            } else if (M(s32, a0, 0x4c) >= 16) {
                v10 = ((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr));
                if (v10 == 2) {
                    M(s32, a0, 0x4c) = 0;
                    M(s32, a0, 0x54)++;
                }
            }
            break;
        case 1:
            IpPanelSetMode(4, 18, 1);
            IpGaugeSetShown(0);
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 2:
            if (BtlMotionEventFind(a0, 3, 0)) {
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
            break;
        case 1:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 2:
            if (M(s32, a0, 0x4c) == 1) {
                movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            } else if (M(s32, a0, 0x4c) == 2) {
                BtlUnitsSetSpeed(a0, 7, 0.0f);
            }
            break;
        case 3:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 4:
            if (M(s32, a0, 0x4c) == 1) {
                movSetPosition(*(s32 *)(*(s32 *)btlMoviePlayerPtr), -26.666687f, -2e+01f);
                movSetSize(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 693.3334f, 5.2e+02f);
                movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2);
                BtlCamMotionStart(M(s32, v4, 0x8), M(s32, v4, 0xc), 0);
                M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.25f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = 119.20001f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 28.7f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = -21.1f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 1.5e+03f;
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = 0x8000;
            } else if (M(s32, a0, 0x4c) == 2) {
                IpPanelSetMode(4, 16, 1);
                IpGaugeSetShown(1);
                BtlUnitsSetSpeed(a0, 2, 1.0f);
            }
            break;
        case 5:
            BtlUnitHitAreaTargets(a0, 0);
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            BtlCamShakeStart(40, 1e+01f, 0.0f, 1e+01f, 0.0f, 1);
            BtlCamShakeSetMoviePos(-26.666687f, -2e+01f);
            CameraStart(1, 64, a0, 0);
            M(s32, a0, 0x28) = M(s32, v8, 0x28);
            M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 6:
            if (M(s32, a0, 0x4c) < 32) {
                v14 = (1.0f - (((f32)(M(s32, a0, 0x4c))) * 0.03125f));
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, v14, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, v14, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, v14, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, v14, 1.0f, 1.0f, 1.0f);
                BtlUnitsSetSpeed(0, 7, (1.0f - v14));
                BtlUnitsSetSpeed(a0, 2, 1.0f);
            } else {
                BtlUnitsSetSpeed(0, 7, 1.0f);
                BtlMovieExit();
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 3:
        if (M(s32, a0, 0x4c) >= 4) {
            M(Block12, a0, 140) = M(Block12, a0, 128);
            M(s32, a0, 0xc0) = 1;
            M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
            BtlMod19FMoveFinish(a0);
            BtlMod19FMoveRelease(a0);
            func_019FCF18(a0);
        }
        break;
    }
}
