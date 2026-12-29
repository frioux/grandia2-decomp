#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 btlUnitMaskPtr[];
extern u8 D_00108354[];
extern u8 D_00108364[];
extern u8 D_015F31F8[];
extern s32 func_015F0070(s32, s32);
extern s32 func_015F0398(s32);
extern s32 func_015F12E8();
extern s32 func_015F1318();

void func_015F0458(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    f32 v20;
    s32 v24;
    f32 v28;
    s32 pad2C;
    f32 v30;
    s32 v34;
    f32 v38;
    s32 pad3C;
    f32 v40;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    M(s32, v4, 0x24)++;
    switch (M(s32, a0, 0x8)) {
    case 0:
        M(s32, v4, 0x18) = 1;
        M(s32, v4, 0x20) = 0;
        M(s32, v4, 0x24) = 0;
        M(s32, v4, 0x28) = *(s32 *)(*(s32 *)btlUnitMaskPtr);
        vC = (((s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v8, 0x58)])) + 128);
        M(f32, v4, 0x2c) = *(f32 *)vC;
        M(s32, v4, 0x30) = 0;
        M(f32, v4, 0x34) = M(f32, vC, 0x8);
        M(f32, v4, 0x38) = (*(f32 *)vC - M(f32, v8, 0x80));
        M(s32, v4, 0x3c) = 0;
        M(f32, v4, 0x40) = (M(f32, vC, 0x8) - M(f32, v8, 0x88));
        njUnitVector((v4 + 56));
        PanelSetValue(4, 18, 1);
        func_001332E0(0);
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
        M(s32, a0, 0x24) = func_015F12E8;
    case 1:
        func_015F0070(a0, v4);
        if (M(s32, a0, 0xc) < 33) {
            func_0010D370(v8, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            func_0010D370(v8, 1, 1.0f);
        } else if (!(M(s32, v4, 0x18))) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
            M(s32, v4, 0x1c)++;
            func_00125CE0(*(s32 *)v4, M(s32, v4, 0x4), 96);
            M(f32, *(s32 *)D_00108364, 0x10) = M(f32, v8, 0x80);
            M(f32, *(s32 *)D_00108364, 0x18) = M(f32, v8, 0x88);
            M(s32, *(s32 *)D_00108364, 0x28) = (((M(s32, v8, 0xa8)) + 0x8000) & 0xffff);
            M(f32, *(s32 *)D_00108364, 0x8) = 0.25f;
        }
        break;
    case 2:
        M(s32, *(s32 *)D_00108364, 0xc) = 0;
        if (M(s32, a0, 0xc) == 32) {
            func_0015E388(*(s32 *)v8, 5);
            func_00114D80();
        } else if (M(s32, a0, 0xc) == 80) {
            func_00114FF0(D_015F31F8, 2);
            movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), func_015F1318, a0);
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        M(s32, *(s32 *)D_00108364, 0xc) = 0;
        if ((((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr)) == 2)) {
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 4:
        M(s32, *(s32 *)D_00108364, 0xc) = 0;
        if (M(s32, a0, 0xc) == 16) {
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
            movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2);
            movSetBrightness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 255);
            movSetDarkness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
            movSetPosition(*(s32 *)(*(s32 *)btlMoviePlayerPtr), -6.666687f, -5.0f);
            movSetSize(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 653.3334f, 4.9e+02f);
            movSetDepth(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, 1.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, 1.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, 1.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, 1.0f, 1.0f, 1.0f, 1.0f);
            func_00256BB0(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            SePlayHeld(0x62c, 0);
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 5:
    case 6:
        if (M(s32, a0, 0xc) < 6) {
            M(s32, *(s32 *)D_00108364, 0xc) = 0;
        }
        break;
    case 7:
        if (M(s32, a0, 0xc) == 1) {
            movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
        } else if (M(s32, a0, 0xc) == 2) {
            func_0010D370(v8, 7, 0.0f);
            *(s32 *)(*(s32 *)D_00108354) = 0;
        }
        break;
    case 8:
        if (M(s32, a0, 0xc) == 1) {
            movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2);
            func_00125CE0(M(s32, v4, 0x8), M(s32, v4, 0xc), 0);
            M(f32, *(s32 *)D_00108364, 0x10) = M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 0x80);
            M(f32, *(s32 *)D_00108364, 0x18) = M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 0x88);
            M(s32, *(s32 *)D_00108364, 0x28) = ((M(s32, M(s32, a0, 0x18), 0xa8)) + 0x8000);
            M(f32, *(s32 *)D_00108364, 0x8) = 0.25f;
        } else if (M(s32, a0, 0xc) == 2) {
            func_0010D370(v8, 2, 1.0f);
            *(f32 *)(*(s32 *)D_00108354) = 1.0f;
            func_00126978(60, 2.5f, 0.5f, 2.5f, 0.5f, 1);
            func_001269F8(-6.666687f, -5.0f);
        }
        v40 = (((f32)((M(s32, v4, 0x24)) - 0x2b8)) * 33.333332f);
        v20 = (M(f32, v4, 0x2c) + (M(f32, v4, 0x38) * v40));
        v24 = 0;
        v28 = (M(f32, v4, 0x34) + (M(f32, v4, 0x40) * v40));
        vC = 1;
        v10 = (vC << 12);
        v14 = *(s32 *)btlUnitsPtr;
        while (((u32)vC < v10)) {
            if (((M(s32, v4, 0x28)) & vC)) {
                v30 = (M(f32, v14, 0x80) - v20);
                v34 = 0;
                v38 = (M(f32, v14, 0x88) - v28);
                njUnitVector(((u8 *)&v30));
                if ((njInnerProduct(((u8 *)&v30), (v4 + 56)) <= 0.0f)) {
                    UnitHitReaction(v14, ((s32)((((double)(atan2f((M(f32, v8, 0x80) - M(f32, v14, 0x80)), (M(f32, v8, 0x88) - M(f32, v14, 0x88))))) * 65536.0) / 6.283184)), 0.0f, 0x401);
                    M(s32, v4, 0x28) = ((M(s32, v4, 0x28)) ^ vC);
                }
            }
            v14 = (v14 + 0x254);
            vC = (vC + vC);
        }
        break;
    case 9:
        if (M(s32, a0, 0xc) == 1) {
            PanelSetValue(4, 16, 1);
            func_001332E0(1);
            func_00126978(100, 2.0f, 0.0f, 2.0f, 0.0f, 0);
            func_00125CE0(M(s32, v4, 0x10), M(s32, v4, 0x14), 0);
            M(f32, *(s32 *)D_00108364, 0x10) = M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 0x80);
            M(f32, *(s32 *)D_00108364, 0x18) = M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a0, 0x18), 0x58)]), 0x88);
            M(s32, *(s32 *)D_00108364, 0x28) = ((M(s32, M(s32, a0, 0x18), 0xa8)) + 0x8000);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 10:
        if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
            func_00114E50();
            func_0011DEB0(v8, 0);
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 11:
        if (M(s32, a0, 0xc) == 64) {
            CameraStart(1, 128, 0, 0);
        }
        if (!((M(s32, a0, 0xc) < 97) || !(M(s32, a0, 0xc) < 129))) {
            func_0010D370(v8, 7, (((f32)((M(s32, a0, 0xc)) - 96)) / 32.0f));
            func_0010D370(v8, 2, 1.0f);
        }
        if (M(s32, a0, 0xc) >= 129) {
            M(s32, a0, 0x24) = 0;
            *(s32 *)a0 = 0;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            func_015F0398(v4);
            BattleFree(M(s32, a0, 0x14));
            break;
        }
        break;
    }
}
