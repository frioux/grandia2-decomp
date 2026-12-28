/* Parked: score 7230. m2c's draft made to compile; not worked over yet. */
#include "common.h"
#include "slots.h"

extern s32 __divdf3(s32, s64);
extern s32 __extendsfdf2(f32);
extern s32 __fixdfsi(s32);
extern s32 __muldf3(s32, s64);
extern void func_0010E170(void *, f32, f32, f32, f32, f32);
extern void BtlCamBlend();
extern s32 D_00108040;
extern s32 btlFrameCount;
extern s32 D_00161890;
extern s32 btlMoviePlayer;
extern s32 D_00164B48;
extern s32 btlCameraShot;
extern s32 D_00165738;
extern s32 D_00165C88;
extern s64 D_00167A50;
extern s32 btlCamera;

void func_00126A10(void) {
    u8 sp[32];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f6;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_v0;
    s32 var_v0_2;
    s64 temp_s1;
    s64 temp_s2;

    if (D_00161890 <= 0) {
        if (D_00108040 & 0xFFFF) {
            temp_v0 = (*(s32 *)((u8 *)(&btlCamera) + -0x2898)) - 1;
            (*(s32 *)((u8 *)(&btlCamera) + -0x2898)) = temp_v0;
            if (temp_v0 <= 0) {
                (*(s32 *)((u8 *)(&btlCamera) + 4)) = 0;
            }
        } else if (D_00164B48 != 2) {
            (*(s32 (**)())((u8 *)(&btlCamera) + 8))(&btlCamera, &btlCameraShot);
            BtlCamBlend();
        }
    }
    if ((*(s32 *)((u8 *)(&btlCameraShot) + 0)) & 0x2000) {
        (*(f32 *)((u8 *)(&D_00165738) + 0)) = (f32) (*(f32 *)((u8 *)(&btlCameraShot) + 0x20));
        (*(f32 *)((u8 *)(&D_00165738) + 0xC)) = (f32) ((*(f32 *)((u8 *)(&btlCameraShot) + 0x14)) - (*(f32 *)((u8 *)(&btlCameraShot) + 0x20)));
        (*(f32 *)((u8 *)(&D_00165738) + 0x10)) = (f32) ((*(f32 *)((u8 *)(&btlCameraShot) + 0x18)) - (*(f32 *)((u8 *)(&btlCameraShot) + 0x24)));
        (*(f32 *)((u8 *)(&D_00165738) + 0x14)) = (f32) ((*(f32 *)((u8 *)(&btlCameraShot) + 0x1C)) - (*(f32 *)((u8 *)(&btlCameraShot) + 0x28)));
        (*(f32 *)((u8 *)(&D_00165738) + 4)) = (f32) (*(f32 *)((u8 *)(&btlCameraShot) + 0x24));
        (*(f32 *)((u8 *)(&D_00165738) + 8)) = (f32) (*(f32 *)((u8 *)(&btlCameraShot) + 0x28));
        temp_f0 = (*(f32 (**)())njDistanceP2PSlot)(&btlCameraShot + 0x14, &btlCameraShot + 0x20);
        temp_s2 = 0x81E0 << 0x2F;
        temp_s1 = D_00167A50;
        (*(f32 *)((u8 *)(&btlCameraShot) + 0x38)) = temp_f0;
        (*(s32 *)((u8 *)(&btlCameraShot) + 0x2C)) = __fixdfsi(__divdf3(__muldf3(__extendsfdf2((*(f32 (**)())acosfSlot)(-(*(f32 *)((u8 *)(&D_00165738) + 0x10)) / temp_f0)), temp_s2), temp_s1));
        (*(f32 *)((u8 *)(&btlCameraShot) + 0x38)) = (f32) ((*(f32 *)((u8 *)(&btlCameraShot) + 0x38)) / (*(f32 *)((u8 *)(&btlCameraShot) + 0x40)));
        (*(s32 *)((u8 *)(&btlCameraShot) + 0x30)) = __fixdfsi(__divdf3(__muldf3(__extendsfdf2((*(f32 (**)())atan2fSlot)((*(f32 *)((u8 *)(&D_00165738) + 0xC)), (*(f32 *)((u8 *)(&D_00165738) + 0x14)))), temp_s2), temp_s1));
    } else {
        temp_f22 = (*(f32 (**)())njSinSlot)((*(s32 *)((u8 *)(&btlCameraShot) + 0x2C)));
        temp_f20 = (*(f32 (**)())njCosSlot)((*(s32 *)((u8 *)(&btlCameraShot) + 0x2C)));
        temp_f21 = (*(f32 (**)())njSinSlot)((*(s32 *)((u8 *)(&btlCameraShot) + 0x30)));
        temp_f1 = (*(f32 *)((u8 *)(&btlCameraShot) + 0x38)) * (*(f32 *)((u8 *)(&btlCameraShot) + 0x40));
        temp_f1_2 = temp_f1 * temp_f22;
        temp_f20_2 = -(temp_f1 * temp_f20);
        temp_f6 = temp_f1_2 * (*(f32 (**)())njCosSlot)((*(s32 *)((u8 *)(&btlCameraShot) + 0x30)));
        temp_f3 = temp_f1_2 * temp_f21;
        (*(f32 *)((u8 *)(&D_00165738) + 0x10)) = temp_f20_2;
        (*(f32 *)((u8 *)(&D_00165738) + 0x14)) = temp_f6;
        (*(f32 *)((u8 *)(&D_00165738) + 0xC)) = temp_f3;
        if ((*(s32 *)((u8 *)(&btlCameraShot) + 0)) & 0x1000) {
            (*(f32 *)((u8 *)(&D_00165738) + 0)) = (f32) (*(f32 *)((u8 *)(&btlCameraShot) + 0x20));
            (*(f32 *)((u8 *)(&D_00165738) + 8)) = (f32) (*(f32 *)((u8 *)(&btlCameraShot) + 0x28));
            (*(f32 *)((u8 *)(&btlCameraShot) + 0x14)) = (f32) ((*(f32 *)((u8 *)(&btlCameraShot) + 0x20)) + temp_f3);
            (*(f32 *)((u8 *)(&btlCameraShot) + 0x18)) = (f32) ((*(f32 *)((u8 *)(&btlCameraShot) + 0x24)) + temp_f20_2);
            (*(f32 *)((u8 *)(&btlCameraShot) + 0x1C)) = (f32) ((*(f32 *)((u8 *)(&btlCameraShot) + 0x28)) + temp_f6);
            (*(f32 *)((u8 *)(&D_00165738) + 4)) = (f32) (*(f32 *)((u8 *)(&btlCameraShot) + 0x24));
        } else {
            temp_f2 = (*(f32 *)((u8 *)(&btlCameraShot) + 0x18)) - temp_f20_2;
            temp_f0_2 = (*(f32 *)((u8 *)(&btlCameraShot) + 0x14)) - temp_f3;
            temp_f1_3 = (*(f32 *)((u8 *)(&btlCameraShot) + 0x1C)) - temp_f6;
            (*(f32 *)((u8 *)(&btlCameraShot) + 0x24)) = temp_f2;
            (*(f32 *)((u8 *)(&D_00165738) + 0)) = temp_f0_2;
            (*(f32 *)((u8 *)(&btlCameraShot) + 0x28)) = temp_f1_3;
            (*(f32 *)((u8 *)(&D_00165738) + 8)) = temp_f1_3;
            (*(f32 *)((u8 *)(&btlCameraShot) + 0x20)) = temp_f0_2;
            (*(f32 *)((u8 *)(&D_00165738) + 4)) = temp_f2;
            if (temp_f2 < 5.0f) {
                if (!(D_00108040 & 0xFFFF)) {
                    (*(f32 *)((u8 *)(&D_00165738) + 4)) = 5.0f;
                    (*(f32 *)((u8 *)(&D_00165738) + 0x10)) = (f32) ((*(f32 *)((u8 *)(&btlCameraShot) + 0x18)) - 5.0f);
                }
            }
        }
    }
    (*(s32 *)((u8 *)(&D_00165738) + 0x18)) = (s32) (*(s32 *)((u8 *)(&btlCameraShot) + 0x34));
    if ((*(s32 *)((u8 *)(&D_00165C88) + 0)) != 0) {
        if ((D_00164B48 != 2) && (temp_v0_2 = (*(s32 *)((u8 *)(&D_00165C88) + 4)) - 1, ((*(s32 *)((u8 *)(&D_00165C88) + 4)) > 0)) && ((*(s32 *)((u8 *)(&D_00165C88) + 4)) = temp_v0_2, (temp_v0_2 <= 0))) {
            var_v0 = btlFrameCount;
            if ((*(f32 *)((u8 *)(&D_00165C88) + 0x10)) == 0.0f) {
                var_v0_2 = var_v0 & 1;
                if ((*(f32 *)((u8 *)(&D_00165C88) + 0x18)) == 0.0f) {
                    (*(f32 *)((u8 *)(&D_00165C88) + 0x1C)) = 0.0f;
                    (*(f32 *)((u8 *)(&D_00165C88) + 0x20)) = 0.0f;
                    (*(s32 *)((u8 *)(&D_00165C88) + 0)) = 0;
                    goto block_22;
                }
            } else {
                goto block_23;
            }
        } else {
block_22:
            var_v0 = btlFrameCount;
block_23:
            var_v0_2 = var_v0 & 1;
        }
        if (var_v0_2 != 0) {
            (*(f32 *)((u8 *)(&D_00165C88) + 0x20)) = (f32) (*(f32 *)((u8 *)(&D_00165C88) + 0x1C));
            if ((*(s32 *)((u8 *)(&D_00165C88) + 4)) <= 0) {
                (*(f32 *)((u8 *)(&D_00165C88) + 0x1C)) = (f32) ((*(f32 *)((u8 *)(&D_00165C88) + 0x10)) + ((*(f32 *)((u8 *)(&D_00165C88) + 0x18)) * ((f32) (*(s32 (**)())syRandSlot)(2, &D_00165C88) * 0.000030517578f)));
            } else {
                temp_f20_3 = (f32) (*(s32 *)((u8 *)(&D_00165C88) + 4)) / (f32) (*(s32 *)((u8 *)(&D_00165C88) + 8));
                (*(f32 *)((u8 *)(&D_00165C88) + 0x1C)) = (f32) ((((*(f32 *)((u8 *)(&D_00165C88) + 0xC)) - (*(f32 *)((u8 *)(&D_00165C88) + 0x10))) * temp_f20_3) + (*(f32 *)((u8 *)(&D_00165C88) + 0x10)) + (((((*(f32 *)((u8 *)(&D_00165C88) + 0x14)) - (*(f32 *)((u8 *)(&D_00165C88) + 0x18))) * temp_f20_3) + (*(f32 *)((u8 *)(&D_00165C88) + 0x18))) * ((f32) (*(s32 (**)())syRandSlot)(2, &D_00165C88) * 0.000030517578f)));
            }
            if (btlFrameCount & 2) {
                (*(f32 *)((u8 *)(&D_00165C88) + 0x1C)) = (f32) -(*(f32 *)((u8 *)(&D_00165C88) + 0x1C));
            }
        }
        if ((*(s32 *)((u8 *)(&D_00165C88) + 0)) == 1) {
            temp_f20_4 = (*(f32 *)((u8 *)(&D_00165738) + 4));
            (*(f32 *)((u8 *)(&D_00165738) + 4)) = (f32) (temp_f20_4 + (*(f32 *)((u8 *)(&D_00165C88) + 0x1C)));
            (*(s32 (**)())njSetCameraSlot)(&D_00165738);
            (*(f32 *)((u8 *)(&D_00165738) + 4)) = temp_f20_4;
        } else {
            func_0010E170(sp, 500.0f, 640.0f, 480.0f, 320.0f, (*(f32 *)((u8 *)(&D_00165C88) + 0x20)) + 240.0f);
            (*(void (**)())njSetCameraSlot)(&D_00165738);
            if (btlMoviePlayer != 0) {
                if ((*(f32 *)((u8 *)(&D_00165C88) + 0x28)) < 0.0f) {
                    (*(s32 (**)())func_00256B00Slot)(btlMoviePlayer, (*(f32 *)((u8 *)(&D_00165C88) + 0x24)), (*(f32 *)((u8 *)(&D_00165C88) + 0x28)) + (*(f32 *)((u8 *)(&D_00165C88) + 0x1C)));
                }
            }
        }
    } else {
        (*(s32 (**)())njSetCameraSlot)(&D_00165738, &D_00165C88);
    }
}
