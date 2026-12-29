/* score 14694 - near miss, registers or instruction order differ */
#pragma nosched
#include "common.h"

extern s32 gFieldDisplay;
extern s32 gCamDefaultScreen;
extern f32 D_0023AF00;
extern f32 D_0023AF04;
extern f32 D_0023AF08;
extern s64 D_00245060;
extern s64 D_00245068;
extern s64 D_00245070;
extern s64 D_00245078;
extern s32 D_2492B0;
extern s32 D_2492F0;
extern s32 D_249300;
extern s32 D_249328;
extern void CamMatrixStackInit();
extern void CamTiltModeClear();
extern s32 (*njUnitMatrixSlot[])(s32 *);
extern s32 (*njRotateYSlot[])(s32 *, s32);
extern s32 (*njCalcVectorSlot[])(s32 *, s32 *, s32 *);
extern f32 (*njCosSlot[])(s32);
extern f32 (*njSinSlot[])(s32);
extern f32 (*D_00101994[])(f32);
extern f32 (*acosfSlot[])(f32);
extern s32 (*D_00101900[])(s32);
extern s32 (*D_0010095C[])(s32 *, s32, s64, s64);
extern s32 (*D_00100A04[])(s32 *, s64, s64, s32);
extern s32 (*D_00100950[])(f32, f32);
extern s32 (*D_00100A08[])(f32);

void CamApply(u8 *arg0) {
    s32 (*temp_a1)(s32 *, s32, s64, s64);
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f12;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f3;
    f32 var_f0;
    f32 var_f12;
    f32 var_f27;
    f32 var_f28;
    f32 var_f29;
    f32 var_f2;
    s32 temp_s2;
    double var_s0;
    s32 var_s0_2;
    s32 var_s2;
    s32 var_v0;
    s32 var_v0_2;
    s64 temp_a2;
    s64 temp_a3;
    u16 temp_s1;
    u8 *temp_s1_2;
    u8 *temp_s4;
    temp_s4 = arg0 + 4;
    CamMatrixStackInit();
    *((s32 *) (((u8 *) (&D_2492F0)) + 4)) = 0;
    *((s32 *) (((u8 *) (&D_2492F0)) + (-0x6D10))) = 0;
    *((f32 *) (((u8 *) (&D_2492F0)) + 8)) = 1.0f;
    njUnitMatrixSlot[0](&D_2492B0);
    njRotateYSlot[0](&D_2492B0, *((s32 *) (((u8 *) arg0) + 0x58)));
    njCalcVectorSlot[0](&D_2492B0, &D_2492F0, &D_249300);
    temp_s1 = *((u16 *) (((u8 *) arg0) + 0));
    temp_f21 = *((f32 *) (((u8 *) arg0) + 0x50));
    var_f28 = *((f32 *) (((u8 *) arg0) + 0x44));
    var_f27 = *((f32 *) (((u8 *) arg0) + 0x48));
    var_f29 = *((f32 *) (((u8 *) arg0) + 0x4C));
    temp_s2 = *((s32 *) (((u8 *) arg0) + 0x54));
    if (temp_s1 & 8) {
        temp_f20 = D_0023AF04;
        var_s0 = (double) (temp_f20 - var_f27);
        if (var_s0 < 0.0) {
            var_s0 = 0.0 - var_s0;
        }
        temp_f0 = (f32) var_s0;
        var_v0 = temp_s1 & 2;
        if ((temp_f0 < 50.0f) && (temp_f0 > 10.0f)) {
            var_f27 = (temp_f20 + var_f27) * 0.5f;
            var_f28 = (D_0023AF00 + var_f28) * 0.5f;
            var_f29 = (D_0023AF08 + var_f29) * 0.5f;
            D_0023AF04 = var_f27;
            D_0023AF00 = var_f28;
            D_0023AF08 = var_f29;
        }
    } else {
        var_v0 = temp_s1 & 2;
    }
    var_v0_2 = temp_s1 & 4;
    if (var_v0 == 0) {
        *((f32 *) (((u8 *) arg0) + 4)) = (f32) ((((*((f32 *) (((u8 *) (&D_249300)) + (-0x6D00)))) * njCosSlot[0](temp_s2 & 0xFFFF)) * temp_f21) + var_f28);
        *((f32 *) (((u8 *) temp_s4) + 4)) = (f32) ((njSinSlot[0](temp_s2) * temp_f21) + var_f27);
        *((f32 *) (((u8 *) temp_s4) + 8)) = (f32) ((((*((f32 *) (((u8 *) (&D_249300)) + 8))) * njCosSlot[0](temp_s2)) * temp_f21) + var_f29);
        var_v0_2 = (*((u16 *) (((u8 *) arg0) + 0))) & 4;
    }
    if (var_v0_2 == 0) {
        temp_f21_2 = var_f28 - (*((f32 *) (((u8 *) arg0) + 4)));
        temp_f26 = var_f27 - (*((f32 *) (((u8 *) temp_s4) + 4)));
        temp_f20_2 = var_f29 - (*((f32 *) (((u8 *) temp_s4) + 8)));
        temp_f25 = temp_f21_2 * temp_f21_2;
        temp_f24 = temp_f20_2 * temp_f20_2;
        temp_f0_2 = D_00101994[0]((temp_f25 + (temp_f26 * temp_f26)) + temp_f24);
        if (!(fabsf(temp_f0_2 - (*((f32 *) (((u8 *) arg0) + 0x50)))) < 0.01f)) {
            *((f32 *) (((u8 *) arg0) + 0x50)) = temp_f0_2;
        }
        temp_f23 = 1.0f / temp_f0_2;
        temp_f0_3 = temp_f26 * temp_f23;
        temp_f3 = fabsf(temp_f0_3);
        *((f32 *) (((u8 *) temp_s4) + 0x10)) = temp_f0_3;
        *((f32 *) (((u8 *) temp_s4) + 0xC)) = (f32) (temp_f21_2 * temp_f23);
        *((f32 *) (((u8 *) temp_s4) + 0x14)) = (f32) (temp_f20_2 * temp_f23);
        if (temp_f3 < 0.99f) {
            temp_f0_4 = D_00101994[0](temp_f25 + temp_f24);
            var_f2 = temp_f20_2 / temp_f0_4;
            if (var_f2 > 1.0f) {
                var_f2 = 1.0f;
            }
            if (var_f2 < (-1.0f)) {
                var_f2 = -1.0f;
            }
            if (temp_f21_2 > 0.0f) {
                var_s0_2 = -((s32) ((((double) acosfSlot[0](-var_f2)) * ((s32) (0x81E0 << 0x2F))) / ((s32) D_00245060)));
            } else {
                var_s0_2 = (s32) ((((double) acosfSlot[0](-var_f2)) * ((s32) (0x81E0 << 0x2F))) / ((s32) D_00245068));
            }
            if (D_00101900[0]((*((s32 *) (((u8 *) arg0) + 0x58))) - var_s0_2) >= 6) {
                *((s32 *) (((u8 *) arg0) + 0x58)) = var_s0_2;
            }
            var_f12 = temp_f0_4 * temp_f23;
            if (var_f12 > 1.0f) {
                var_f12 = 1.0f;
            }
            if (var_f12 < (-1.0f)) {
                var_f12 = -1.0f;
            }
            if (temp_f26 >= 0.0f) {
                var_s2 = -((s32) ((((double) acosfSlot[0](var_f12)) * ((s32) (0x81E0 << 0x2F))) / ((s32) D_00245070)));
            } else {
                var_s2 = (s32) ((((double) acosfSlot[0](var_f12)) * ((s32) (0x81E0 << 0x2F))) / ((s32) D_00245078));
            }
            if (D_00101900[0]((*((s32 *) (((u8 *) arg0) + 0x54))) - var_s2) >= 5) {
                *((s32 *) (((u8 *) arg0) + 0x54)) = var_s2;
            }
        }
    }
    temp_a1 = D_0010095C[0];
    *((s64 *) (((u8 *) (&D_249328)) + 0)) = (s64) (*((f32 *) (((u8 *) arg0) + 4)));
    *((s64 *) (((u8 *) (&D_249328)) + 8)) = (s64) (*((f32 *) (((u8 *) temp_s4) + 8)));
    *((s64 *) (((u8 *) (&D_249328)) + 0x10)) = (s64) (*((f32 *) (((u8 *) temp_s4) + 0x10)));
    *((s64 *) (((u8 *) (&D_249328)) + 0x18)) = (s64) (*((s64 *) (((u8 *) temp_s4) + 0x18)));
    *((s64 *) (((u8 *) (&D_249328)) + 0x20)) = (s64) (*((s64 *) (((u8 *) temp_s4) + 0x20)));
    *((s64 *) (((u8 *) (&D_249328)) + 0x28)) = (s64) (*((s64 *) (((u8 *) temp_s4) + 0x28)));
    temp_a2 = *((s64 *) (((u8 *) temp_s4) + 0x30));
    temp_a3 = *((s64 *) (((u8 *) temp_s4) + 0x38));
    *((s64 *) (((u8 *) (&D_249328)) + 0x30)) = temp_a2;
    *((s64 *) (((u8 *) (&D_249328)) + 0x38)) = temp_a3;
    *((f32 *) (((u8 *) (&D_249328)) + (-0x6CD8))) = (f32) ((*((f32 *) (((u8 *) (&D_249328)) + (-0x6CD8)))) + (*((f32 *) (((u8 *) arg0) + 0x60))));
    *((f32 *) (((u8 *) (&D_249328)) + 4)) = (f32) ((*((f32 *) (((u8 *) (&D_249328)) + 4))) + (*((f32 *) (((u8 *) arg0) + 0x64))));
    *((s64 *) (((u8 *) (&D_249328)) + 8)) = (f32) (((f32) (*((s64 *) (((u8 *) (&D_249328)) + 8)))) + (*((f32 *) (((u8 *) arg0) + 0x68))));
    temp_a1(&D_249328, temp_a1, temp_a2, temp_a3);
    *((s64 *) (((u8 *) (&gCamDefaultScreen)) + 0)) = (s64) (*((s64 *) (((u8 *) (&gFieldDisplay)) + 4)));
    *((s64 *) (((u8 *) (&gCamDefaultScreen)) + 8)) = (s64) (*((s64 *) (((u8 *) (&gFieldDisplay)) + 0xC)));
    *((s32 *) (((u8 *) (&gCamDefaultScreen)) + 0x10)) = (s32) (*((s32 *) (((u8 *) (&gFieldDisplay)) + 0x14)));
    temp_s1_2 = (&gFieldDisplay) + 0x18;
    D_00100A04[0](&gCamDefaultScreen, *((s64 *) (((u8 *) (&gFieldDisplay)) + 4)), *((s64 *) (((u8 *) (&gFieldDisplay)) + 0xC)), *((s32 *) (((u8 *) (&gFieldDisplay)) + 0x14)));
    if ((*((u16 *) (((u8 *) arg0) + 0))) & 0x10) {
        temp_f12 = *((f32 *) (((u8 *) arg0) + 0x5C));
        D_00100950[0](temp_f12, temp_f12 * (*((f32 *) (((u8 *) (&gFieldDisplay)) + 0x2C))));
        var_f0 = (f32) (*((s64 *) (((u8 *) (&gFieldDisplay)) + 4)));
    } else {
        D_00100950[0](1.0f, *((f32 *) (((u8 *) (&gFieldDisplay)) + 0x2C)));
        var_f0 = (*((f32 *) (((u8 *) arg0) + 0x5C))) * ((f32) (*((s64 *) (((u8 *) (&gFieldDisplay)) + 4))));
    }
    *((f32 *) (((u8 *) (&gFieldDisplay)) + 0x18)) = var_f0;
    *((f32 *) (((u8 *) temp_s1_2) + 4)) = (f32) (*((f32 *) (((u8 *) (&gCamDefaultScreen)) + 4)));
    *((f32 *) (((u8 *) temp_s1_2) + 8)) = (f32) (*((s64 *) (((u8 *) (&gCamDefaultScreen)) + 8)));
    *((f32 *) (((u8 *) temp_s1_2) + 0xC)) = (f32) (*((f32 *) (((u8 *) (&gCamDefaultScreen)) + 0xC)));
    *((s32 *) (((u8 *) temp_s1_2) + 0x10)) = (s32) (*((s32 *) (((u8 *) (&gCamDefaultScreen)) + 0x10)));
    D_00100A08[0](*((f32 *) (((u8 *) (&gFieldDisplay)) + 0x18)));
    D_0023AF00 = var_f28;
    D_0023AF04 = var_f27;
    D_0023AF08 = var_f29;
    CamTiltModeClear();
    NO_TAIL_CALL();
}
