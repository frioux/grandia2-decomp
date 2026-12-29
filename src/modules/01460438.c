#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 btlFlareStrengthPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_01461AD8[];
extern s32 func_01460108(s32, s32);
extern s32 func_014603A8(s32);
extern s32 func_01460F50(s32, s32);
extern s32 FxMod146Draw();
extern s32 FxMod146MovieFrame();

void FxMod146Update(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        IpPanelSetMode(4, 18, 1);
        IpGaugeSetShown(0);
        M(s32, a0, 0x24) = FxMod146Draw;
        M(s32, v4, 0x10) = 1;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_01460108(a0, v4);
        if (M(s32, a0, 0xc) < 33) {
            BtlUnitsSetSpeed(v8, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            BtlUnitsSetSpeed(v8, 1, 1.0f);
        } else if (!(M(s32, v4, 0x10))) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
            M(s32, v4, 0x14)++;
            BtlCamMotionStart(*(s32 *)v4, M(s32, v4, 0x4), 96);
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, v8, 0x80);
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, v8, 0x88);
            M(s32, *(s32 *)btlCamMotionPtr, 0x28) = (((M(s32, v8, 0xa8)) + 0x8000) & 0xffff);
            if (*(s32 *)v8 >= 4) {
                vC = *(s32 *)(M(s32, v8, 0x120));
            } else {
                vC = 0;
            }
            switch (vC) {
            case 162:
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = (((M(s32, *(s32 *)btlCamMotionPtr, 0x28)) + 0x4000) & 0xffff);
                break;
            }
        }
        break;
    case 2:
        M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        if (M(s32, a0, 0xc) == 32) {
            UnitEffectSetState(*(s32 *)v8, 5);
            BtlMovieInit();
        } else if (M(s32, a0, 0xc) == 80) {
            BtlMoviePlay(D_01461AD8, 2);
            movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), FxMod146MovieFrame, a0);
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        if ((((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr)) == 2)) {
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 4:
        M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        if (M(s32, a0, 0xc) == 16) {
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
            movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2);
            movSetBrightness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 255);
            movSetDarkness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
            movSetPosition(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0.0f, 0.0f);
            movSetSize(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 6.4e+02f, 4.8e+02f);
            movSetDepth(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, 0.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, 0.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, 0.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, 0.0f, 1.0f, 1.0f, 1.0f);
            movSetVisible(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            M(s32, v4, 0x1c) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 5:
        if (M(s32, a0, 0xc) < 31) {
            v10 = (((f32)(M(s32, a0, 0xc))) / 3e+01f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, v10, 1.0f, 1.0f, 1.0f);
        }
        if (M(s32, a0, 0xc) < 100) {
            M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        }
        if (M(s32, a0, 0xc) == 100) {
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
        }
        break;
    case 6:
        if (M(s32, v4, 0x14) == 3) {
            switch (M(s32, a0, 0xc)) {
            case 0:
                BtlCamMotionStart(M(s32, v4, 0x8), M(s32, v4, 0xc), 0);
                vC = ((((M(s32, v8, 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = *(f32 *)vC;
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, vC, 0x8);
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = M(s32, v4, 0x18);
                break;
            case 1:
                movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2);
                break;
            case 2:
                IpPanelSetMode(4, 16, 1);
                IpGaugeSetShown(1);
                BtlUnitsSetSpeed(M(s32, a0, 0x18), 2, 1.0f);
                *(f32 *)(*(s32 *)btlFlareStrengthPtr) = 1.0f;
                break;
            }
        }
        if (((M(s32, a0, 0x8) == 6) && !(*(s32 *)(*(s32 *)btlMoviePlayerPtr)))) {
            BtlMovieExit();
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 7:
        if (M(s32, a0, 0xc) < 33) {
            BtlUnitsSetSpeed(v8, 7, (((f32)(M(s32, a0, 0xc))) / 32.0f));
            BtlUnitsSetSpeed(v8, 2, 1.0f);
        }
        if (M(s32, a0, 0xc) >= 33) {
            *(s32 *)a0 = 0;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            CameraStart(1, 120, 0, 0);
            BtlUnitsSetSpeed(v8, 7, 1.0f);
            M(s32, a0, 0x24) = 0;
            func_014603A8(v4);
            BattleFree(M(s32, a0, 0x14));
            return;
        }
        break;
    }
    func_01460F50(a0, v4);
    M(s32, v4, 0x1c)++;
}
