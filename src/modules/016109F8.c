#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlMoviePlayerPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_016129A8[];
extern s32 func_01610448(s32, s32);
extern s32 func_01610938(s32);
extern s32 FxMod161Draw();
extern s32 FxMod161MovieFrame(s32, s32, s32, s32);
extern s32 BtlMod161CameraShot();
extern s32 BtlMod161CameraShot2();

void FxMod161Update(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    v4 = M(s32, a0, 0x18);
    v8 = M(s32, a0, 0x14);
    vC = (v8 + 80);
    M(s32, v8, 0x3c)++;
    switch (M(s32, a0, 0x8)) {
    case 0:
        IpPanelSetMode(4, 18, 1);
        IpGaugeSetShown(0);
        M(s32, v8, 0x38) = 1;
        M(s32, v8, 0x40) = 0;
        M(s32, v8, 0x3c) = 0;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_01610448(a0, v8);
        if (M(s32, a0, 0xc) < 33) {
            BtlUnitsSetSpeed(v4, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            BtlUnitsSetSpeed(v4, 1, 1.0f);
        } else if (!(M(s32, v8, 0x38))) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x24) = FxMod161Draw;
            CameraStart(0, 96, v4, BtlMod161CameraShot);
            M(s32, v8, 0x40) = 1;
        }
        break;
    case 2:
        if (M(s32, a0, 0xc) == 32) {
            UnitEffectSetState(*(s32 *)v4, 5);
            BtlMovieInit();
        } else if (M(s32, a0, 0xc) == 80) {
            BtlMoviePlay(D_016129A8, 4);
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), FxMod161MovieFrame, a0);
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        if ((((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr)) == 2)) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
        }
        break;
    case 4:
        if (M(s32, a0, 0xc) == 16) {
            movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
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
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
            M(s32, v8, 0x40) = 2;
            SePlayHeld(0x63b, 0);
        }
        break;
    case 5:
        if (M(s32, a0, 0xc) < 33) {
            v10 = (((f32)(M(s32, a0, 0xc))) / 32.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, v10, 1.0f, 1.0f, 1.0f);
            if (M(s32, v8, 0xec) != 191) {
                BtlUnitsSetSpeed(v4, 1, (1.0f - v10));
            }
        } else {
            BtlUnitsSetSpeed(v4, 1, 0.0f);
            EnvSkySetColor(0.0f, 0.0f, 0.0f);
        }
        break;
    case 6:
        if (M(s32, a0, 0xc) == 1) {
            BtlCamMotionStart(M(s32, v8, 0x28), M(s32, v8, 0x2c), 0);
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, v8, 0x44);
            M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 55.0f;
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, v8, 0x48);
            M(s32, *(s32 *)btlCamMotionPtr, 0x28) = M(s32, v8, 0x4c);
        } else if (M(s32, a0, 0xc) == 2) {
            M(s32, vC, 0x84)++;
            M(s32, vC, 0x88) = 0;
            M(s32, vC, 0x94) = 0;
            M(s32, vC, 0x98) = 0;
        }
        M(s32, v8, 0x3c) = 0;
        break;
    case 7:
        if (M(s32, v8, 0x3c) < 13) {
            v10 = (((f32)(M(s32, v8, 0x3c))) / 12.0f);
            v10 = (v10 * 0.7f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, v10, 1.0f, 1.0f, 1.0f);
            if (M(s32, v8, 0x3c) == 12) {
                ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
            }
        }
        break;
    case 8:
        switch (M(s32, a0, 0xc)) {
        case 1:
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            movSetVisible(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
            break;
        case 2:
            BtlUnitsSetSpeed(M(s32, a0, 0x18), 1, 1.0f);
            BtlUnitsSetSpeed(M(s32, a0, 0x18), 2, 0.0f);
            CameraStart(0, 0, v4, BtlMod161CameraShot);
            M(s32, vC, 0x84)++;
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            break;
        case 40:
            switch (M(s32, v8, 0xec)) {
            case 143:
                CameraStart(0, 60, v4, BtlMod161CameraShot2);
                break;
            }
            break;
        }
        break;
    case 9:
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 10:
        switch (M(s32, v8, 0xec)) {
        case 143:
            if (M(s32, a0, 0xc) == 30) {
                M(s32, a0, 0xc) = 0;
                M(s32, a0, 0x8)++;
            }
            break;
        default:
            M(s32, a0, 0x8)++;
            break;
        }
        break;
    case 11:
        if (M(s32, a0, 0xc) == 1) {
            M(s32, v8, 0x40)++;
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
            movSetVisible(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
        } else if (M(s32, a0, 0xc) == 2) {
            BtlCamMotionStart(M(s32, v8, 0x30), M(s32, v8, 0x34), 0);
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, v8, 0x44);
            M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 25.0f;
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, v8, 0x48);
            M(s32, *(s32 *)btlCamMotionPtr, 0x28) = M(s32, v8, 0x4c);
        } else if (M(s32, a0, 0xc) == 3) {
            IpPanelSetMode(4, 16, 1);
            IpGaugeSetShown(1);
            BtlUnitsSetSpeed(v4, 1, 0.0f);
            BtlUnitsSetSpeed(v4, 2, 1.0f);
            M(s32, vC, 0x84)++;
        }
        if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
            FxMod161MovieFrame(a0, 0x2710, 0, 0);
        }
        break;
    case 12:
        if (((M(s32, a0, 0xc) < 41) && *(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
            v10 = (1.0f - (((f32)(M(s32, a0, 0xc))) / 4e+01f));
            v10 = (v10 * 0.7f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, v10, 1.0f, 1.0f, 1.0f);
        }
        if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
            BtlMovieExit();
            M(s32, v4, 0x50)++;
            M(s32, v4, 0x54) = 0;
            CameraStart(1, 128, 0, 0);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 13:
        if (M(s32, a0, 0xc) < 33) {
            BtlUnitsSetSpeed(v4, 7, (((f32)(M(s32, a0, 0xc))) / 32.0f));
            BtlUnitsSetSpeed(v4, 2, 1.0f);
        }
        if (M(s32, a0, 0xc) >= 64) {
            *(s32 *)a0 = 0;
            M(s32, a0, 0x24) = 0;
            M(s32, v4, 0x50)++;
            M(s32, v4, 0x54) = 0;
            func_01610938(v8);
            return;
        }
        break;
    }
    M(s32, vC, 0x88)++;
    M(s32, vC, 0x8c) = ((M(s32, vC, 0x8c)) + (M(s32, vC, 0x90)));
    switch (M(s32, vC, 0x84)) {
    case 1:
        if (((M(s32, vC, 0x88) >= 33) && (M(s32, vC, 0x88) < 65))) {
            M(f32, vC, 0x94) = M(f32, vC, 0x98) = (1.0f - ((njCos(((((M(s32, vC, 0x88)) - 33) * 0x8000) / 31)) * 0.5f) + 0.5f));
        } else if (M(s32, vC, 0x88) == 65) {
            M(f32, vC, 0x94) = M(f32, vC, 0x98) = 1.0f;
            M(s32, vC, 0x88) = 0;
            M(s32, vC, 0x84)++;
            M(s32, v8, 0x3c) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 2:
        M(f32, vC, 0x94) = 1.0f;
        break;
    case 3:
        M(s32, vC, 0x94) = 0;
        break;
    case 4:
        M(f32, vC, 0x94) = 1.0f;
        break;
    case 5:
        if (M(s32, vC, 0x88) < 41) {
            M(f32, vC, 0x94) = (1.0f - (((f32)(M(s32, vC, 0x88))) / 4e+01f));
        }
        break;
    default:
        M(s32, vC, 0x94) = 0;
        break;
    }
}
