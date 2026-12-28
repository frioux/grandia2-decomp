/* Parked: m2c draft made to compile. */
#include "common.h"

extern s32 D_00161AC0;
extern s32 D_00161B18;
extern s32 D_001689A0;
extern s32 D_00168A58;
extern u8 * D_00161AD4;
extern s32 D_00165738[];
extern s32  DrawViewSet();
extern s32  func_0010DFD8();
extern s32  func_0010E170();
extern f32 func_00118688();
extern s32  func_00118B08();
extern s32  func_0013C110();
extern s32  func_0013CB10();

void func_0013B598(void) {
    u8 sp[288];
    s32 sp20;
    f32 sp60;
    f32 sp64;
    s32 sp68;
    f32 sp6C;
    f32 sp70;
    s32 sp74;
    u8 *sp78;
    s32 *sp7C;
    f32 sp80;
    f32 sp84;
    f32 sp88;
    f32 sp90;
    f32 spA0;
    f32 spB0;
    f32 spB4;
    f32 spB8;
    f32 spBC;
    f32 spC0;
    f32 spD0;
    f32 spD4;
    s32 spD8;
    s32 spDC;
    f32 spF0;
    f32 spF4;
    f32 spF8;
    s32 spFC;
    f32 sp100;
    f32 sp104;
    f32 sp108;
    s32 sp10C;
    f32 sp110;
    f32 sp114;
    f32 sp118;
    s32 sp11C;
    s32 (*temp_a1_3)(s32 *, s32, s32, s32, s32);
    s32 (*temp_a1_4)(s32, s32, s32, s32, s32);
    s32 (*temp_a1_5)(s32, s32, s32);
    s32 (*temp_a1_6)(s32 *, s32);
    s32 (*temp_a2_2)(s32 *, s32, s32);
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f1;
    f32 temp_f2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f2;
    s32 *temp_a1;
    s32 *temp_t0;
    s32 *temp_v0_10;
    s32 *temp_v0_6;
    s32 *temp_v0_8;
    s32 *temp_v0_9;
    s32 *temp_v1;
    s32 *temp_v1_2;
    s32 *temp_v1_3;
    s32 *temp_v1_4;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_v0_11;
    s32 temp_v0_7;
    s32 var_s0_2;
    s32 var_s2;
    s32 var_v0;
    u8 *temp_a1_2;
    u8 *temp_a2;
    u8 *temp_s1;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v0_4;
    u8 *temp_v0_5;
    u8 *var_s0;

    temp_v1 = *(s32 **)0x1703A0;
    if (temp_v1 != 0) {
        temp_a0 = (*(s32 *)((u8 *)(temp_v1) + 0));
        if (temp_a0 == 0x45) {
            (*(s32 (**)())0x100A14)(*(s32 **)0x1703AC);
            (*(s32 (**)())0x1004DC)(0x3F800000, 0x3F800000, 0x3F800000);
            (*(s32 (**)())0x1004E0)(0, 0x3F800000);
            (*(s32 (**)())0x1004D8)(0x3F800000, 0, 0);
            var_s2 = 0;
            temp_a1 = *(s32 **)0x1703A0;
            temp_a2 = *(void **)0x1703B8;
            (*(f32 *)((u8 *)(temp_a2) + 0xC)) = 0.0f;
            temp_v0 = temp_a1 + ((*(s32 *)((u8 *)(temp_a1) + 0xB8)) * 8);
            temp_a0_2 = (*(s32 *)((u8 *)(temp_a1) + 4)) * 0x555;
            (*(f32 *)((u8 *)(temp_a2) + 8)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x90));
            (*(s32 *)((u8 *)(temp_a2) + 0x18)) = temp_a0_2;
            (*(f32 *)((u8 *)(temp_a2) + 0x10)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x94));
            temp_v0_2 = *(void **)0x1703B8;
            (*(f32 *)((u8 *)(temp_v0_2) + 0x24)) = (f32) (((*(f32 (**)())0x100A44)(temp_a0_2, temp_v0, temp_a2, 0x555) * 0.1f) + 1.0f);
            temp_v0_3 = *(void **)0x1703B8;
            temp_f0 = (-(*(f32 (**)())0x100A44)((*(s32 *)((u8 *)(temp_v0_2) + 0x18))) * 0.05f) + 1.0f;
            (*(f32 *)((u8 *)(temp_v0_3) + 0x20)) = temp_f0;
            (*(f32 *)((u8 *)(temp_v0_3) + 0x28)) = temp_f0;
            (*(s32 (**)())0x100478)(temp_v0_3);
            temp_v0_4 = *(void **)0x1703B8;
            (*(s32 *)((u8 *)(temp_v0_4) + 0x18)) = 0;
            (*(f32 *)((u8 *)(temp_v0_4) + 0x20)) = 1.0f;
            (*(f32 *)((u8 *)(temp_v0_4) + 0x28)) = 1.0f;
            (*(f32 *)((u8 *)(temp_v0_4) + 0x24)) = 1.0f;
            (*(s32 (**)())0x1004E0)(0, 0);
            do {
                if (var_s2 != (*(s32 *)((u8 *)(*(s32 **)0x1703A0) + 0xB8))) {
                    temp_a1_2 = *(void **)0x1703B8;
                    temp_v0_5 = *(s32 **)0x1703A0 + (var_s2 * 8);
                    (*(f32 *)((u8 *)(temp_a1_2) + 8)) = (f32) (*(f32 *)((u8 *)(temp_v0_5) + 0x90));
                    (*(f32 *)((u8 *)(temp_a1_2) + 0x10)) = (f32) (*(f32 *)((u8 *)(temp_v0_5) + 0x94));
                    (*(s32 (**)())0x100478)(temp_a1_2, temp_a1_2);
                }
                var_s2 += 1;
            } while (var_s2 < 5);
            DrawViewSet(0);
        } else if ((temp_a0 & 0x40) && ((*(s32 *)((u8 *)(temp_v1) + 0x74)) < 0xD)) {
            temp_s1 = ((*(s32 *)((u8 *)((*(void **)((u8 *)(temp_v1) + 0x18))) + 0x58)) * 0x254) + &D_00161B18;
            if ((*(s32 *)((u8 *)(temp_s1) + 0)) < 4) {
                (*(s32 (**)())0x100A14)(*(s32 *)0x1703AC, 0x254);
                var_s0 = *(void **)0x1703A8;
            } else {
                (*(s32 (**)())0x100A14)(*(s32 **)0x1703B4, 0x254);
                var_s0 = *(void **)0x1703B0;
            }
            (*(s32 (**)())0x1004DC)(0x3F800000, 0x3F800000, 0x3F800000);
            (*(s32 (**)())0x1004E0)(0, 0x3F800000);
            (*(s32 (**)())0x1004D8)(0x3F800000, 0, 0);
            (*(f32 *)((u8 *)(var_s0) + 8)) = (f32) ((*(f32 *)((u8 *)(temp_s1) + 0x80)) + (*(f32 *)((u8 *)(temp_s1) + 0x98)));
            (*(f32 *)((u8 *)(var_s0) + 0xC)) = func_00118688((*(s32 *)((u8 *)(temp_s1) + 0)));
            temp_f2 = (f32) ((*(s32 *)((u8 *)(*(s32 **)0x1703A0) + 4)) & 0x1F);
            (*(f32 *)((u8 *)(var_s0) + 0x10)) = (f32) ((*(f32 *)((u8 *)(temp_s1) + 0x88)) + (*(f32 *)((u8 *)(temp_s1) + 0xA0)));
            if (temp_f2 < 8.0f) {
                var_f0 = 8.0f - temp_f2;
                goto block_16;
            }
            if (temp_f2 < 16.0f) {
                var_f0 = temp_f2 - 8.0f;
block_16:
                temp_f0_2 = var_f0 * 0.125f;
                var_f2 = (temp_f0_2 * temp_f0_2 * 0.25f) - 0.25f;
            } else {
                if (!(temp_f2 < 24.0f)) {
                    var_f0_2 = temp_f2 - 24.0f;
                } else {
                    var_f0_2 = 24.0f - temp_f2;
                }
                temp_f0_3 = var_f0_2 * 0.125f;
                var_f2 = (temp_f0_3 * temp_f0_3 * -0.25f) + 0.25f;
            }
            temp_f0_4 = var_f2 + 1.0f;
            (*(f32 *)((u8 *)(var_s0) + 0x24)) = (f32) (1.0f - var_f2);
            (*(f32 *)((u8 *)(var_s0) + 0x20)) = temp_f0_4;
            (*(f32 *)((u8 *)(var_s0) + 0x28)) = temp_f0_4;
            (*(s32 (**)())0x100478)(var_s0);
            DrawViewSet(0);
        }
        (*(s32 (**)())0x100A68)(0);
        temp_v1_2 = *(s32 **)0x1703A0;
        if ((*(s32 *)((u8 *)(temp_v1_2) + 0x78)) != 0) {
            if ((*(s32 *)((u8 *)(temp_v1_2) + 0x8C)) == 0) {
                func_0013C110();
            } else {
                func_0013CB10();
            }
        }
        if ((*(s32 *)((u8 *)(*(s32 **)0x1703A0) + 0)) == 0x10) {
            (*(s32 (**)())0x10087C)(0x10);
            temp_v0_6 = *(s32 **)0x1703A0;
            func_0010E170( 200.0f,  640.0f,  480.0f,  (*(f32 *)((u8 *)(temp_v0_6) + 0x30)),  (*(f32 *)((u8 *)(temp_v0_6) + 0x34)));
            (*(s32 (**)())0x10070C)(&sp20);
            (*(s32 (**)())0x100960)(&sp20, 0x6000);
            temp_a1_3 = *(s32 (**)())0x100A78;
            temp_a1_3(&sp20, temp_a1_3, 0, 0, 0x41800000);
            temp_a2_2 = *(s32 (**)())0x1008F8;
            temp_a2_2(&sp20, ((*(s32 *)((u8 *)(*(s32 **)0x1703A0) + 0x20)) - 0x1010) & 0xFFFF, temp_a2_2);
            (*(s32 (**)())0x100900)(&sp20, (*(s32 *)((u8 *)(*(s32 **)0x1703A0) + 0x28)));
            (*(s32 (**)())0x1007FC)(&sp20, 0, 0, 0);
            if ((((*(s32 *)((u8 *)(*(s32 **)0x1703A0) + 0x20)) - 0x5010) & 0xFFFF) <= 0x8000) {
                (*(s32 (**)())0x1008F0)(&sp20, 0x8000);
            }
            (*(s32 (**)())0x10095C)(&sp20);
            sp78 = D_00161AD4;
            sp7C = &D_001689A0;
            sp6C = 1.0f;
            sp64 = 3.0f;
            var_s0_2 = 0;
            sp74 = 0;
            sp70 = 1.0f;
            var_v0 = 0 & 1;
            do {
                temp_v0_7 = var_s0_2 & 2;
                if (var_v0 != 0) {
                    if (temp_v0_7 == 0) {
                        sp60 = 4.0f;
                    } else {
                        sp60 = -4.0f;
                    }
                    sp68 = 0;
                } else {
                    sp60 = 0.0f;
                    if (temp_v0_7 != 0) {
                        sp68 = 0xC0800000;
                    } else {
                        sp68 = 0x40800000;
                    }
                }
                if (var_s0_2 == 4) {
                    sp64 = -3.0f;
                }
                temp_v1_3 = *(s32 **)0x1703A0;
                if ((var_s0_2 == (*(s32 *)((u8 *)(temp_v1_3) + 0xC))) && ((*(s32 *)((u8 *)(temp_v1_3) + 0x1C)) == 0) && ((*(s32 *)((u8 *)(temp_v1_3) + 0x24)) == 0) && ((*(f32 *)((u8 *)(temp_v1_3) + 0x2C)) >= 0.0f)) {
                    (*(s32 (**)())0x10083C)(0, &sp60, &sp80);
                    temp_v1_4 = *(s32 **)0x1703A0;
                    if ((*(s32 *)((u8 *)(temp_v1_4) + 0xBC)) == var_s0_2) {
                        (*(f32 *)((u8 *)(temp_v1_4) + 0xC0)) = sp80;
                        (*(f32 *)((u8 *)(temp_v1_4) + 0xC4)) = sp84;
                    }
                    sp60 = sp80;
                    (*(f32 *)((u8 *)(temp_v1_4) + 0x10)) = sp80;
                    sp64 = sp84;
                    (*(f32 *)((u8 *)(temp_v1_4) + 0x14)) = sp84;
                    var_f0_3 = (*(f32 *)((u8 *)(temp_v1_4) + 0x2C));
                    if (!(var_f0_3 < 8.0f)) {
                        var_f0_3 = 16.0f - var_f0_3;
                    }
                    temp_f0_5 = var_f0_3 + 16.0f;
                    sp6C = temp_f0_5;
                    sp70 = temp_f0_5;
                    if ((var_s0_2 == 7) && ((*(s32 *)((u8 *)(*(s32 **)0x1703A0) + 0x38)) != 0)) {
                        func_0010DFD8();
                    } else {
                        func_0010DFD8();
                        if (var_s0_2 >= 4) {
                            sp64 = -3.0f;
                        } else {
                            sp64 = 3.0f;
                        }
                        sp6C = 1.0f;
                        sp70 = 1.0f;
                    }
                } else {
                    if ((var_s0_2 == 7) && ((*(s32 *)((u8 *)(*(s32 **)0x1703A0) + 0x38)) != 0)) {
                        (*(s32 (**)())0x100618)(&sp60, 8, 0x12);
                    } else {
                        (*(s32 (**)())0x100618)(&sp60, var_s0_2, 0x12);
                    }
                    if ((*(s32 *)((u8 *)(*(s32 **)0x1703A0) + 0xBC)) == var_s0_2) {
                        (*(s32 (**)())0x10083C)(0, &sp60, &sp90);
                        temp_v0_8 = *(s32 **)0x1703A0;
                        (*(f32 *)((u8 *)(temp_v0_8) + 0xC0)) = sp90;
                        (*(f32 *)((u8 *)(temp_v0_8) + 0xC4)) = (*(s32 *)(sp + 0x94));
                    }
                    if (var_s0_2 == (*(s32 *)((u8 *)(*(s32 **)0x1703A0) + 0xC))) {
                        (*(s32 (**)())0x10083C)(0, &sp60, &spA0);
                        temp_v0_9 = *(s32 **)0x1703A0;
                        (*(f32 *)((u8 *)(temp_v0_9) + 0x10)) = spA0;
                        (*(f32 *)((u8 *)(temp_v0_9) + 0x14)) = (*(s32 *)(sp + 0xA4));
                    }
                }
                var_s0_2 += 1;
                var_v0 = var_s0_2 & 1;
            } while (var_s0_2 < 8);
            (*(s32 (**)())0x10334C)(0x3E4CCCCD, 0x3E4CCCCD, 0x3E4CCCCD);
            (*(s32 (**)())0x103364)(1);
            sp84 = -0.3f;
            sp88 = 0.8f;
            sp80 = 0.0f;
            (*(s32 (**)())0x100AA4)(&sp80);
            (*(s32 (**)())0x103390)(sp80, sp84, sp88);
            temp_a1_4 = *(s32 (**)())0x10336C;
            temp_a1_4(1, temp_a1_4, 0x3F800000, 0x3F800000, 0x3F800000);
            (*(s32 (**)())0x10337C)(1, 0);
            (*(s32 (**)())0x103380)(1, 0x3F800000);
            temp_a1_5 = *(s32 (**)())0x103368;
            temp_a1_5(1, temp_a1_5, 0x3F800000);
            (*(s32 (**)())0x103350)(0);
            (*(s32 (**)())0x103394)(0);
            (*(s32 (**)())0x103370)();
            (*(s32 (**)())0x103304)(*(s32 *)0x1703A4);
            (*(s32 (**)())0x100A68)(0);
            spB0 = 500.0f;
            spB4 = 640.0f;
            spB8 = 480.0f;
            spBC = 320.0f;
            spC0 = 240.0f;
            func_0010E170();
            (*(s32 (**)())0x10080C)();
            temp_a1_6 = *(s32 *)0x10095C;
            temp_a1_6(D_00165738, temp_a1_6);
            if ((*(s32 *)((u8 *)(*(s32 **)0x1703A0) + 4)) >= 0x10) {
                (*(s32 (**)())0x100884)(1);
                (*(s32 (**)())0x100A14)(&D_00161AC0);
                (*(s32 (**)())0x1009F4)(3, 0xFFFFFFFF);
                spD0 = 1.0f;
                temp_v0_10 = *(s32 **)0x1703A0;
                spD4 = 1.0f;
                spD8 = 0;
                spDC = 0;
                func_00118B08(&spD0, ((*(s32 *)((u8 *)(temp_v0_10) + 0xC)) << 5) + &D_00168A58, (*(f32 *)((u8 *)(temp_v0_10) + 0x30)) + 64.0f, (*(f32 *)((u8 *)(temp_v0_10) + 0x34)) + 56.0f, 0.625f);
                (*(s32 (**)())0x100880)();
                (*(s32 (**)())0x100588)(0, 8);
                (*(s32 (**)())0x100588)(1, 0xA);
                temp_t0 = *(s32 **)0x1703A0;
                spFC = 0xFFA0A0C0;
                sp10C = 0xFF000070;
                temp_v0_11 = (*(s32 *)((u8 *)(temp_t0) + 0xC)) << 5;
                spF0 = (*(f32 *)((u8 *)(temp_t0) + 0x10)) + 20.0f;
                sp11C = 0xFF000070;
                spF4 = (*(f32 *)((u8 *)(temp_t0) + 0x14)) + 20.0f;
                temp_f0_6 = (*(f32 *)((u8 *)(temp_t0) + 0x30)) + 64.0f;
                sp100 = temp_f0_6;
                spF8 = 0.61728394f;
                sp110 = temp_f0_6 + *(temp_v0_11 + &D_00168A58);
                sp118 = 0.61728394f;
                sp108 = 0.61728394f;
                temp_f1 = (*(f32 *)((u8 *)(temp_t0) + 0x34)) + 56.0f + (*(f32 *)((u8 *)((&D_00168A58 + temp_v0_11)) + 4));
                sp114 = temp_f1;
                sp104 = temp_f1;
                (*(s32 (**)())0x1005E4)(&spF0, 3, 1, 0xFF000070);
                (*(s32 (**)())0x100588)(0, 8);
                (*(s32 (**)())0x100588)(1, 6);
            }
        }
    }
}
