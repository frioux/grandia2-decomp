#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlMoviePlayerPtr[];
extern u8 D_00108354[];
extern u8 D_00108364[];
extern u8 D_01045EB0[];
extern u8 D_01046040[];
extern s32 func_01039F48(s32);
extern s32 func_0103A278(s32);
extern s32 func_0103B8B0();
extern s32 func_0103BB20();
extern s32 func_0103BE10();

void func_0103A358(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[256];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(ActionPartyMoveBegin(a0))) return;
            PanelSetValue(4, 18, 1);
            func_001332E0(0);
            *(s32 *)D_01046040 = a0;
            M(s32, a0, 0x118) = func_0010F410(36);
            v4 = M(s32, a0, 0x118);
            CameraStart(0, 64, a0, func_0103BE10);
            M(s32, v4, 0x20) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            func_0010C1B0(a0);
            func_01039F48(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(s32, a0, 0x4c) < 33) {
                func_0010D370(a0, 6, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
            } else if (!(M(s32, v4, 0x20) || (M(s32, a0, 0x28) != M(s32, v8, 0x44)))) {
                func_00114D80();
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x4c) == 32) {
                func_00114FF0(D_01045EB0, 4);
                movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), func_0103BB20, *(s32 *)(*(s32 *)btlMoviePlayerPtr));
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            if (*(s32 *)(*(s32 *)btlMoviePlayerPtr)) {
                vC = ((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr));
                if (vC == 2) {
                    M(s32, a0, 0x4c) = 0;
                    M(s32, a0, 0x54)++;
                }
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) >= 17) {
                movSetBrightness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 255);
                movSetDarkness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
                movSetPosition(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0.0f, 0.0f);
                movSetSize(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 6.4e+02f, 4.8e+02f);
                movSetDepth(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 5.8e+04f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, 0.0f, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, 0.0f, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, 0.0f, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, 0.0f, 1.0f, 1.0f, 1.0f);
                movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
                func_00256BB0(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            if (M(s32, a0, 0x4c) < 33) {
                v10 = (((f32)(M(s32, a0, 0x4c))) / 32.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, v10, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, v10, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, v10, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, v10, 1.0f, 1.0f, 1.0f);
                *(f32 *)(*(s32 *)D_00108354) = (1.0f - v10);
                func_001218A8(1.0f, 1.0f, 1.0f, 0.8f, v10);
                func_00121920(njSin(M(s32, a0, 0xa8)), 0.0f, njCos(M(s32, a0, 0xa8)), v10);
                func_00121A38(0.2f, v10);
                if (M(s32, a0, 0x4c) == 1) {
                    M(s32, v4, 0x18) = func_001217A0(0x10000);
                    M(s32, v4, 0x1c) = func_001217A0(0x10000);
                    func_00121A68(M(s32, v4, 0x18), (M(f32, a0, 0x80) + (njSin(((M(s32, a0, 0xa8)) + 0x4800)) * 4.5e+03f)), (M(f32, a0, 0x84) + 1e+02f), (M(f32, a0, 0x88) + (njCos(((M(s32, a0, 0xa8)) + 0x4800)) * 4.5e+03f)));
                    func_00121A68(M(s32, v4, 0x1c), (M(f32, a0, 0x80) + (njSin(((M(s32, a0, 0xa8)) - 0x4800)) * 4.5e+03f)), (M(f32, a0, 0x84) + 1e+02f), (M(f32, a0, 0x88) + (njCos(((M(s32, a0, 0xa8)) - 0x4800)) * 4.5e+03f)));
                    func_00121B18(M(s32, v4, 0x18), 1.0f, 1.0f, 1.0f, 0.8f);
                    func_00121B18(M(s32, v4, 0x1c), 1.0f, 1.0f, 1.0f, 0.8f);
                    func_00121B68(M(s32, v4, 0x18), 4e+03f, 5e+03f);
                    func_00121B68(M(s32, v4, 0x1c), 4e+03f, 5e+03f);
                }
                func_00121AB0(M(s32, v4, 0x18), (v10 * 0.3f));
                func_00121AB0(M(s32, v4, 0x1c), (v10 * 0.3f));
            } else {
                ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
                M(s32, a0, 0x54)++;
            }
            break;
        case 4:
            break;
        case 5:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x108) = 0;
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x104) = func_0103B8B0;
            M(f32, a0, 0x3c) = 0.32f;
            M(s32, a0, 0x54)++;
        case 6:
            if (M(s32, a0, 0x4c) < 0x101) {
                v10 = (((f32)(M(s32, a0, 0x4c))) / 256.0f);
                func_00121AB0(M(s32, v4, 0x18), ((v10 * 0.7f) + 0.3f));
                func_00121AB0(M(s32, v4, 0x1c), ((v10 * 0.7f) + 0.3f));
                func_00121A38(((1.0f - v10) * 0.2f), 1.0f);
            }
            if (KeyListFind(a0, 3, 0)) {
                M(f32, a0, 0x108) = 1e+01f;
            }
            if (0.0f < M(f32, a0, 0x108)) {
                M(f32, a0, 0x84) = (M(f32, a0, 0x84) + M(f32, a0, 0x108));
                M(f32, a0, 0x108) = (M(f32, a0, 0x108) - 1.0f);
            }
            break;
        case 7:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 8:
            if (M(s32, a0, 0x4c) == 2) {
                movSetDepth(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3.0f);
                func_0010D370(0, 7, 0.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            func_00125CE0(M(s32, v4, 0x8), M(s32, v4, 0xc), 0);
            M(f32, *(s32 *)D_00108364, 0x8) = 0.25f;
            M(s32, *(s32 *)D_00108364, 0x30) = 2;
            M(s32, *(s32 *)D_00108364, 0x24) = 0x800;
            M(f32, *(s32 *)D_00108364, 0x10) = -438.0f;
            M(f32, *(s32 *)D_00108364, 0x14) = 3e+02f;
            func_001218A8(1.0f, 1.0f, 1.0f, 1.0f, 0.0f);
            func_00121920(1.0f, 0.0f, 0.0f, 0.0f);
            func_00121A38(0.0f, 0.0f);
            func_00121848(M(s32, v4, 0x18));
            func_00121848(M(s32, v4, 0x1c));
            M(s32, a0, 0x28) = M(s32, v8, 0x38);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x3c) = 0.5f;
            M(s32, a0, 0x84) = 0;
            M(s32, a0, 0x104) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            M(s32, *(s32 *)D_00108364, 0xc) = 0;
            break;
        case 2:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 3:
            if (M(s32, a0, 0x4c) == 1) {
                PanelSetValue(4, 16, 1);
                func_001332E0(1);
                func_0010D370(a0, 2, 1.0f);
                *(f32 *)(*(s32 *)D_00108354) = 1.0f;
                movSetPosition(*(s32 *)(*(s32 *)btlMoviePlayerPtr), -13.333313f, -1e+01f);
                movSetSize(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 666.6666f, 5e+02f);
                movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 4);
                vC = 0;
                while (vC < 8) {
                    v20[vC] = 0;
                    vC = (vC + 1);
                }
                vC = 8;
                while (vC < 16) {
                    v20[vC] = (((f32)(vC - 8)) / 8.0f);
                    vC = (vC + 1);
                }
                vC = 16;
                while (vC < 0x100) {
                    v20[vC] = 1.0f;
                    vC = (vC + 1);
                }
                func_00256A78(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, ((u8 *)v20));
                M(s32, a0, 0x54)++;
            }
            break;
        case 4:
            if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
                CameraStart(1, 64, 0, 0);
                func_00114E50();
                (*(s32 (**)(s32, s32, s32, s32))func_00117848Slot)(1, -0x1000000, 0, 60);
                func_0010D370(0, 7, 1.0f);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 5:
            if (M(s32, a0, 0x4c) == 8) {
                func_00126978(40, 1.2e+02f, 0.0f, 6e+01f, 0.0f, 0);
                func_0011DEB0(a0, 0);
            }
            if (M(s32, a0, 0x4c) >= 65) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        M(Block12, a0, 140) = M(Block12, a0, 128);
        func_00156718(a0);
        func_0103A278(a0);
        break;
    }
}
