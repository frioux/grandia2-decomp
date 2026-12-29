#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlMoviePlayerPtr[];
extern u8 D_00108354[];
extern u8 D_00108364[];
extern u8 D_0106B060[];
extern u8 D_0106B0A4[];
extern s32 func_01067940(s32);
extern s32 func_01067C30(s32);
extern s32 func_01068E90();
extern s32 func_01069418();

void func_01067D10(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(ActionPartyMoveBegin(a0))) return;
            PanelSetValue(4, 18, 1);
            func_001332E0(0);
            *(s32 *)D_0106B0A4 = a0;
            M(s32, a0, 0x118) = func_0010F410(28);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x18) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            func_0010C1B0(a0);
            func_01067940(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(s32, a0, 0x4c) < 33) {
                func_0010D370(a0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                func_0010D370(a0, 1, 1.0f);
            } else if (!(M(s32, v4, 0x18) || (M(s32, a0, 0x28) != M(s32, v8, 0x44)))) {
                func_00125CE0(M(s32, v4, 0x10), M(s32, v4, 0x14), 64);
                M(f32, *(s32 *)D_00108364, 0x10) = M(f32, a0, 0x80);
                M(f32, *(s32 *)D_00108364, 0x18) = M(f32, a0, 0x88);
                M(s32, *(s32 *)D_00108364, 0x28) = ((M(s32, a0, 0xa8)) + 0x8000);
                func_00114D80();
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        M(s32, *(s32 *)D_00108364, 0xc) = 0;
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x4c) == 50) {
                func_00114FF0(D_0106B060, 1);
                movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), func_01068E90, *(s32 *)(*(s32 *)btlMoviePlayerPtr));
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            vC = ((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr));
            if (vC == 2) {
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
                func_00256BB0(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
                M(s32, a0, 0x4c) = 0;
                SePlayHeld(0x37d, 0);
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) < 64) {
                v10 = (((f32)(M(s32, a0, 0x4c))) / 64.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, v10, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, v10, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, v10, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, v10, 1.0f, 1.0f, 1.0f);
                *(f32 *)(*(s32 *)D_00108354) = (1.0f - v10);
            } else {
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, 1.0f, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, 1.0f, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, 1.0f, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, 1.0f, 1.0f, 1.0f, 1.0f);
                ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
                *(s32 *)(*(s32 *)D_00108354) = 0;
                func_0012B4D0(0);
                func_0012BD10(0.0f, 0.0f, 0.0f);
                M(s32, a0, 0xc) = 0;
                M(s32, a0, 0x8) = ((M(s32, a0, 0x8)) & (-5));
                M(s32, a0, 0x28) = M(s32, v8, 0x4c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x84);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                movSetDepth(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 6e+04f);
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
            if (M(s32, a0, 0x4c) == 2) {
                func_0010D370(a0, 7, 0.0f);
            }
            break;
        case 3:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 4:
            if (M(s32, a0, 0x4c) == 1) {
                CameraStart(0, 0, a0, func_01069418);
                movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2);
                movSetDepth(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3.0f);
            } else if (M(s32, a0, 0x4c) == 2) {
                M(s32, a0, 0x8) = ((M(s32, a0, 0x8)) | 4);
                func_0012B4D0(1);
                func_0012BD10(1.0f, 1.0f, 1.0f);
                *(f32 *)(*(s32 *)D_00108354) = 1.0f;
                func_0010D370(a0, 7, 0.0f);
                func_0010D370(a0, 3, 1.0f);
                M(s32, a0, 0x28) = M(s32, v4, 0x8);
                M(s32, a0, 0x2c) = 0;
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0xc);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
                func_0010C908(a0, func_0010C130(a0, 3, 0));
            }
            break;
        case 5:
            PanelSetValue(4, 16, 1);
            func_001332E0(1);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 6:
            if (!(!(*(s32 *)(*(s32 *)btlMoviePlayerPtr)) || !(M(s32, a0, 0x4c) < 121))) {
                v10 = (1.0f - (((f32)(M(s32, a0, 0x4c))) / 1.2e+02f));
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, v10, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, v10, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, v10, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, v10, 1.0f, 1.0f, 1.0f);
                if (M(s32, a0, 0x4c) == 64) {
                    func_0011DEB0(a0, 0);
                }
            } else {
                func_00114E50();
                CameraStart(1, 64, 0, 0);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 7:
            if (M(s32, a0, 0x4c) < 32) {
                func_0010D370(a0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                func_0010D370(a0, 3, 1.0f);
            } else {
                func_0010D370(0, 7, 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
            M(s32, a0, 0x28) = M(s32, v8, 0x38);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(Block12, a0, 140) = M(Block12, a0, 128);
            func_00156718(a0);
            func_01067C30(a0);
        }
        break;
    }
}
