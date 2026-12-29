#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 btlUnitMaskPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_015734D8[];
extern s32 func_01570070(s32, s32);
extern s32 func_01570590(s32);
extern s32 FxMod157MovieFrame();

void FxMod157Update(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        IpPanelSetMode(4, 18, 1);
        IpGaugeSetShown(0);
        M(s32, v4, 0x64) = 1;
        M(s32, a0, 0xc) = 0;
        CameraStart(4, 64, v8, 0);
        M(s32, a0, 0x8)++;
    case 1:
        func_01570070(a0, v4);
        if (M(s32, a0, 0xc) < 33) {
            BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            BtlUnitsSetSpeed(v8, 1, 1.0f);
        } else if (!(M(s32, v4, 0x64))) {
            BtlMovieInit();
            UnitEffectSetState(*(s32 *)v8, 5);
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
        }
        break;
    case 2:
        if (M(s32, a0, 0xc) == 16) {
            BtlMoviePlay(D_015734D8, 4);
            movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), FxMod157MovieFrame, *(s32 *)(*(s32 *)btlMoviePlayerPtr));
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        vC = ((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr));
        if (vC == 2) {
            M(s32, v4, 0x68) = 0;
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 4:
        break;
    case 5:
        switch (M(s32, v4, 0x68)) {
        case 0:
            BtlCamMotionStart(*(s32 *)v4, M(s32, v4, 0x4), 0);
            M(s32, *(s32 *)btlCamMotionPtr, 0x30) = 1;
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 0x80);
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 0x88);
            M(s32, *(s32 *)btlCamMotionPtr, 0x28) = 0x8000;
            M(s32, v4, 0x68)++;
            break;
        case 1:
            SePlayHeld(0x5f0, 0);
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
            movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2);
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
            BtlUnitsSetSpeed(v8, 2, 1.0f);
            BtlUnitsSetSpeed(v8, 5, 0.0f);
            M(s32, a0, 0xc) = 0;
            M(s32, v4, 0x68)++;
            break;
        case 2:
            break;
        case 3:
            M(s32, a0, 0xc) = 0;
            M(s32, v4, 0x68)++;
        case 4:
            if (M(s32, a0, 0xc) == 1) {
                BtlCamMotionStart(M(s32, v4, 0x8), M(s32, v4, 0xc), 0);
                M(s32, *(s32 *)btlCamMotionPtr, 0x30) = 1;
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 0x80);
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 0x88);
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = 0x8000;
                M(s32, a0, 0x8)++;
            }
            break;
        }
        break;
    case 6:
        if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
            IpPanelSetMode(4, 16, 1);
            IpGaugeSetShown(1);
            BtlMovieExit();
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 7:
        if (M(s32, a0, 0xc) < 32) {
            BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0xc))) / 32.0f));
            BtlUnitsSetSpeed(v8, 2, 1.0f);
        } else {
            BtlUnitsSetSpeed(0, 7, 1.0f);
            M(s32, a0, 0x8)++;
        }
        break;
    case 8:
        if (!(M(s32, a0, 0x24))) {
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 9:
        if (M(s32, a0, 0xc) >= 4) {
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            CameraStart(1, 64, 0, 0);
            *(s32 *)a0 = 0;
            func_01570590(a0);
        }
        return;
    }
    if (M(s32, a0, 0x24)) {
        switch (M(s32, v4, 0x4c)) {
        case 0:
            if (M(f32, v4, 0x50) < 1.0f) {
                M(f32, v4, 0x50) = (M(f32, v4, 0x50) + 0.016666668f);
                if (1.0f < M(f32, v4, 0x50)) {
                    M(f32, v4, 0x50) = 1.0f;
                    M(s32, v4, 0x4c)++;
                }
            }
            break;
        case 1:
            M(s32, v4, 0x60) = ((M(s32, v4, 0x60)) + 128);
            break;
        case 2:
        case 3:
            M(s32, v4, 0x60) = ((M(s32, v4, 0x60)) + 128);
            v10 = *(s32 *)btlUnitsPtr;
            v14 = M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v8, 0x58)]), 0x80);
            v18 = M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v8, 0x58)]), 0x88);
            vC = 1;
            while ((u32)vC < 0x1000) {
                if ((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & vC) {
                    if (!((*(s32 *)v10 == M(s32, v8, 0x58)) || ((M(s32, v10, 0x64)) & 0x802))) {
                        v1C = njSqrt((((v14 - M(f32, v10, 0x80)) * (v14 - M(f32, v10, 0x80))) + ((v18 - M(f32, v10, 0x88)) * (v18 - M(f32, v10, 0x88)))));
                        if ((M(f32, v10, 0x70) + M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v8, 0x58)]), 0x70)) < v1C) {
                            v1C = ((v1C - M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v8, 0x58)]), 0x70)) / M(f32, v4, 0x5c));
                            BtlUnitMoveDir(v10, ((s32)((((double)atan2f((v14 - M(f32, v10, 0x80)), (v18 - M(f32, v10, 0x88)))) * 65536.0) / 6.283184)), (v1C * 25.0f), 3);
                        }
                    }
                    if (!((M(s32, v10, 0x64)) & 0x800)) {
                        M(s32, v10, 0x6c) = 0;
                    }
                }
                vC = (vC << 1);
                v10 = (v10 + 0x254);
            }
            if (0.0f < M(f32, v4, 0x54)) {
                if (0.00375f < M(f32, v4, 0x58)) {
                    M(f32, v4, 0x58) = (M(f32, v4, 0x58) - 0.0010484f);
                }
                M(f32, v4, 0x54) = (M(f32, v4, 0x54) - M(f32, v4, 0x58));
            }
            if (!((M(s32, v4, 0x4c) != 3) || !(0.0f < M(f32, v4, 0x50)))) {
                M(f32, v4, 0x50) = (M(f32, v4, 0x50) - 0.03125f);
                if (M(f32, v4, 0x50) <= 0.0f) {
                    M(s32, v4, 0x50) = 0;
                    M(s32, a0, 0x24) = 0;
                }
            }
            break;
        }
    }
}
