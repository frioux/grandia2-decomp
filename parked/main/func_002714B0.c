/* score 33945: a compiling draft from the disc's code, not yet worked on. */
#include "common.h"
/* G: 8 */

s32 __extendsfdf2(f32);
s32 dpdiv(s64, s32);
f32 dptofp(s32);
s32 thVec4DotToW();
s32 thVec4LengthSqToW(f32 *);
s32 thVec4LengthSqToWCopy(f32 *);
s32 thVec4DotToWCopy(f32 *, f32 *);
s32 sqrt(s32);
extern f32 D_002E82A0;
extern f32 D_002E8320;

void func_002714B0(void *arg0) {
    u8 sp[0x400];
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    f32 sp44;
    f32 sp48;
    s32 sp4C;
    f32 sp50;
    f32 sp54;
    f32 sp58;
    f32 sp5C;
    f32 sp60;
    f32 sp64;
    f32 sp68;
    f32 sp6C;
    f32 sp70;
    f32 sp74;
    f32 sp78;
    f32 sp7C;
    f32 sp80;
    f32 sp84;
    f32 sp88;
    f32 sp8C;
    f32 sp90;
    f32 sp94;
    f32 sp98;
    s32 sp9C;
    f32 spA0;
    f32 spA4;
    f32 spA8;
    f32 spAC;
    f32 spB0;
    f32 spB4;
    f32 spB8;
    f32 spBC;
    f32 spC0;
    f32 spC4;
    f32 spC8;
    f32 spCC;
    f32 spD0;
    f32 spD4;
    f32 spD8;
    f32 spDC;
    f32 spE0;
    f32 spE4;
    f32 spE8;
    f32 spEC;
    f32 spF0;
    f32 spF4;
    f32 spF8;
    f32 spFC;
    f32 sp100;
    u32 sp104;
    f32 sp108;
    f32 sp10C;
    f32 sp110;
    s64 sp120;
    f32 *temp_fp;
    f32 *temp_s2;
    f32 *temp_s2_2;
    f32 *temp_s2_3;
    f32 *temp_s2_4;
    f32 *temp_s2_5;
    f32 *temp_s2_6;
    f32 *temp_s2_7;
    f32 *temp_s4;
    f32 *temp_s4_2;
    f32 *temp_s4_3;
    f32 *temp_s4_4;
    f32 *temp_s4_5;
    f32 *temp_s4_6;
    f32 *temp_s5;
    f32 *temp_s6;
    f32 *temp_s6_2;
    f32 *temp_s6_3;
    f32 *temp_s6_4;
    f32 *temp_s6_5;
    f32 *temp_s6_6;
    f32 *var_fp;
    f32 *var_s0_2;
    f32 *var_s2;
    f32 *var_s4;
    f32 *var_s5;
    f32 *var_s6;
    f32 *var_v1;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f21_3;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f23_3;
    f32 temp_f23_4;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f24_3;
    f32 temp_f24_4;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f26_3;
    f32 temp_f26_4;
    f32 var_f20;
    f32 var_f21_2;
    f32 var_f22;
    f32 var_f22_2;
    f32 var_f23;
    f32 var_f24;
    f32 var_f25;
    f32 var_f26;
    f32 var_f27;
    f32 var_f28;
    f32 var_f29;
    f32 var_f30;
    f32 var_f31;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_f1;
    s32 temp_s0;
    s32 temp_s3;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_f21;
    s32 var_s0;
    s32 var_s2_2;
    s32 var_s3;
    s32 var_v0;
    s32 var_v0_2;
    u32 temp_a0_4;
    u32 temp_a0_5;
    u32 temp_s3_2;
    u32 temp_v0;
    u32 var_s3_2;
    sp100 = 0.0f;
    var_fp = &D_002E8320;
    var_s6 = (&D_002E8320) + 0x40;
    var_s4 = (&D_002E8320) + 0x30;
    temp_s2 = (&D_002E8320) - 0x8C;
    sp108 = *((f32 *) (((s8 *) arg0) + 0x50));
    sp10C = *((f32 *) (((s8 *) arg0) + 0x54));
    sp110 = *((f32 *) (((s8 *) arg0) + 0x58));
    var_f22 = *((f32 *) (((s8 *) arg0) + 0x20));
    var_f24 = *((f32 *) (((s8 *) arg0) + 0x30));
    var_f23 = *((f32 *) (((s8 *) arg0) + 0x34));
    var_f26 = *((f32 *) (((s8 *) arg0) + 0x38));
    var_f21 = *((s32 *) (((s8 *) arg0) + 0x3C));
    var_f29 = *((f32 *) (((s8 *) arg0) + 0x40));
    var_f28 = *((f32 *) (((s8 *) arg0) + 0x44));
    var_f27 = *((f32 *) (((s8 *) arg0) + 0x48));
    var_f25 = *((f32 *) (((s8 *) arg0) + 0x4C));
    *((f32 *) (((s8 *) (&D_002E8320)) + 0x20)) = sp100;
    *((f32 *) (((s8 *) (&D_002E8320)) + 0x2C)) = sp100;
    temp_s0 = ((s32) (*((s32 *) (((s8 *) (&D_002E8320)) + (-0x80))))) >> 0x10;
    *((f32 *) (((s8 *) (&D_002E8320)) + 0x28)) = sp100;
    *((f32 *) (((s8 *) (&D_002E8320)) + 0x24)) = sp100;
    var_s5 = *((f32 **) (((s8 *) arg0) + 0));
    sp104 = *((u32 *) (((s8 *) arg0) + 0x1C));
    sp100 = *((f32 *) (((s8 *) (&D_002E8320)) + (-0x8C)));
    var_f30 = *((f32 *) (((s8 *) (&D_002E8320)) + (-0x88)));
    var_f31 = *((f32 *) (((s8 *) (&D_002E8320)) + (-0x84)));
    if (!((*((s32 *) (((s8 *) (&D_002E8320)) + (-0x80)))) & 1)) {
        goto block_4;
    }
    var_f21 = *((s32 *) (((s8 *) (&D_002E8320)) + (-0x80)));
    var_f24 = *((f32 *) (((s8 *) (&D_002E8320)) + (-0x8C)));
    var_f23 = var_f30;
    var_f26 = var_f31;
    sp1C = *((f32 *) (((s8 *) (&D_002E8320)) + 0x20));
    var_s3 = (((s32) (*((s32 *) (((s8 *) (&D_002E8320)) + (-0x80))))) >> 1) | 0x80000000;
    var_s5 = temp_s2;
    sp10 = var_f29;
    sp14 = var_f28;
    sp18 = var_f27;
    sp120 = (s64) ((&D_002E8320) - 0x7C);
    thVec4DotToW(sp, &sp10, var_f24, var_f23, var_f26, var_f21);
    var_f25 = sp1C;
    if (var_f25 < ((f32) var_f21)) {
        goto block_9;
    }
    var_s5 = (&D_002E8320) - 0x90;
    var_s2 = (&D_002E8320) - 0x70;
    if (!((*((s32 *) (((s8 *) (&D_002E8320)) + (-0x90)))) & 0x80000000)) {
        goto block_8;
    }
    var_f24 = *((f32 *) (((s8 *) var_s2) + 0x180));
    var_s0 = temp_s0 >> 1;
    var_f23 = *((f32 *) (((s8 *) var_s2) + 0x184));
    var_f22 = var_f25;
    var_f26 = *((f32 *) (((s8 *) var_s2) + 0x188));
    var_f30 += var_f25 * var_f23;
    var_f31 += var_f25 * var_f26;
    sp100 += var_f25 * var_f24;
    goto block_14;
    block_4:
    var_s3 = ((s32) (*((s32 *) (((s8 *) (&D_002E8320)) + (-0x80))))) >> 1;
    if (!(temp_s0 & 1)) {
        goto block_6;
    }
    var_s0 = (temp_s0 >> 1) | 0x80000000;
    goto block_7;
    block_6:
    var_s0 = temp_s0 >> 1;
    block_7:
    var_s2 = temp_s2 + 0x1C;
    goto block_14;
    block_8:
    var_s0 = temp_s0 >> 1;
    goto block_14;
    block_9:
    temp_a0 = temp_s0 & 1;
    if (temp_a0 == 0) {
        goto block_11;
    }
    var_s0 = (temp_s0 >> 1) | 0x80000000;
    goto block_12;
    block_11:
    var_s0 = temp_s0 >> 1;
    block_12:
    var_f22 = -var_f25;
    var_f24 = *((f32 *) (((s8 *) sp120) + 0));
    var_f23 = *((f32 *) (((s8 *) sp120) + 4));
    var_s2 = sp120 + 0xC;
    var_f26 = *((f32 *) (((s8 *) sp120) + 8));
    var_f30 += var_f22 * var_f23;
    var_f31 += var_f22 * var_f26;
    sp100 += var_f22 * var_f24;
    if (temp_a0 == 0) {
        goto block_15;
    }
    temp_f21 = 1.0f / var_f22;
    sp20 = sp108;
    sp24 = sp10C;
    sp28 = sp110;
    sp2C = 0.0f;
    thVec4LengthSqToWCopy(&sp20);
    temp_f24 = *((f32 *) (((s8 *) var_s5) + 0));
    temp_s5 = var_s5 + 4;
    __extendsfdf2(sp2C);
    temp_f23 = *((f32 *) (((s8 *) var_s5) + 4));
    temp_f26 = *((f32 *) (((s8 *) temp_s5) + 4));
    var_s5 = (temp_s5 + 4) + 4;
    var_f20 = dptofp(dpdiv(0xFFC0 << 0x2E, sqrt(__extendsfdf2(sp2C))));
    sp3C = 0.0f;
    var_f24 = (temp_f24 * temp_f21) + (2.0f * var_f29);
    var_f23 = (temp_f23 * temp_f21) + (2.0f * var_f28);
    var_f26 = (temp_f26 * temp_f21) + (2.0f * var_f27);
    sp30 = var_f24;
    sp34 = var_f23;
    sp38 = var_f26;
    thVec4LengthSqToW(&sp30);
    var_f21_2 = sp3C;
    goto block_40;
    block_14:
    var_fp += 8;
    block_15:
    if (!(var_s3 & 1)) {
        goto block_18;
    }
    temp_fp = var_s4 + 0xC;
    var_s0_2 = var_s6;
    temp_f1 = (s32) D_002E82A0;
    temp_a0_2 = (temp_f1 >> 0x1E) & 1;
    var_s3_2 = (temp_f1 * 4) | temp_a0_2;
    if (temp_a0_2 == 0) {
        goto block_67;
    }
    goto loop_49;
    block_18:
    temp_s3 = var_s3 >> 1;
    if (!(temp_s3 & 1)) {
        goto block_20;
    }
    goto block_25;
    block_20:
    var_s3 = temp_s3 >> 1;
    if (!(var_s0 & 1)) {
        goto block_23;
    }
    var_s0 = (var_s0 >> 1) | 0x80000000;
    goto block_24;
    block_23:
    var_s0 = var_s0 >> 1;
    block_24:
    var_s2 += 0x8;
    goto block_14;
    block_25:
    temp_s2_2 = var_s2 + 4;
    temp_s2_3 = temp_s2_2 + 4;
    temp_f24_2 = (*((f32 *) (((s8 *) var_s2) + 0))) - sp108;
    temp_f23_2 = (*((f32 *) (((s8 *) var_s2) + 4))) - sp10C;
    var_s3 = (temp_s3 >> 1) | 0x80000000;
    temp_f26_2 = (*((f32 *) (((s8 *) temp_s2_2) + 4))) - sp110;
    sp40 = temp_f24_2;
    sp44 = temp_f23_2;
    var_f22 = 0.0f;
    sp48 = temp_f26_2;
    sp4C = 0;
    temp_s2_4 = temp_s2_3 + 4;
    sp50 = var_f29;
    sp54 = var_f28;
    sp58 = var_f27;
    sp5C = 0.0f;
    thVec4DotToW(&sp40, &sp50);
    temp_f20 = *((f32 *) (((s8 *) temp_s2_3) + 4));
    sp60 = temp_f24_2;
    temp_s2_5 = temp_s2_4 + 4;
    sp64 = temp_f23_2;
    sp68 = temp_f26_2;
    var_f25 = sp5C;
    sp6C = 0.0f;
    thVec4LengthSqToW(&sp60);
    var_f21 = (s32) sp6C;
    var_f26 = *((f32 *) (((s8 *) var_s6) + (-4)));
    var_v0 = 0;
    var_f23 = *((f32 *) (((s8 *) var_s6) + (-8)));
    var_f24 = *((f32 *) (((s8 *) var_s6) + (-0xC)));
    if (!(var_f25 > 0.0f)) {
        goto block_27;
    }
    var_v0 = 2;
    block_27:
    if (!(((f32) var_f21) < temp_f20)) {
        goto block_29;
    }
    var_v0 |= 1;
    block_29:
    var_s5 = (f32 *) var_v0;
    if (var_s5 == ((f32 *) 3)) {
        goto block_31;
    }
    var_s0 = var_s0 >> 1;
    var_s2 = temp_s2_5 + 0x10;
    goto block_14;
    block_31:
    temp_f20_2 = *((f32 *) (((s8 *) temp_s2_4) + 4));
    __extendsfdf2((f32) var_f21);
    temp_s2_6 = temp_s2_5 + 4;
    temp_f0 = dptofp(dpdiv(0xFFC0 << 0x2E, sqrt(__extendsfdf2((f32) var_f21))));
    var_f25 *= temp_f0;
    var_a0 = 1;
    if (temp_f20_2 < ((f32) var_f21)) {
        goto block_33;
    }
    var_a0 = 0;
    block_33:
    var_f21 = (s32) temp_f0;
    temp_f22 = var_f25;
    if (var_a0 == 0) {
        goto block_35;
    }
    var_f25 *= temp_f20_2 * (((f32) var_f21) * ((f32) var_f21));
    block_35:
    var_f24 = *((f32 *) (((s8 *) temp_s2_5) + 4));
    temp_s2_7 = temp_s2_6 + 4;
    temp_a0_3 = var_s0 & 1;
    var_f23 = *((f32 *) (((s8 *) temp_s2_6) + 4));
    var_f22 = var_f25;
    var_f26 = *((f32 *) (((s8 *) temp_s2_7) + 4));
    var_s2 = (temp_s2_7 + 4) + 4;
    if (temp_a0_3 == 0) {
        goto block_37;
    }
    var_s0 = (var_s0 >> 1) | 0x80000000;
    goto block_38;
    block_37:
    var_s0 = var_s0 >> 1;
    block_38:
    var_f30 += var_f25 * var_f23;
    var_f31 += var_f25 * var_f26;
    sp100 += var_f25 * var_f24;
    if (temp_a0_3 == 0) {
        goto block_14;
    }
    temp_s6 = var_s6 - 0xC;
    sp70 = sp108;
    sp74 = sp10C;
    sp78 = sp110;
    sp7C = 0.0f;
    thVec4LengthSqToWCopy(&sp70);
    temp_f21_2 = -(((f32) var_f21) / temp_f22);
    temp_f24_3 = *((f32 *) (((s8 *) temp_s6) + 0));
    temp_s6_2 = temp_s6 + 4;
    __extendsfdf2(sp7C);
    temp_f23_3 = *((f32 *) (((s8 *) temp_s6) + 4));
    temp_f26_3 = *((f32 *) (((s8 *) temp_s6_2) + 4));
    var_s6 = (temp_s6_2 + 4) + 4;
    var_f20 = dptofp(dpdiv(0xFFC0 << 0x2E, sqrt(__extendsfdf2(sp7C))));
    sp8C = 0.0f;
    var_f24 = (temp_f24_3 * temp_f21_2) + (2.0f * var_f29);
    var_f23 = (temp_f23_3 * temp_f21_2) + (2.0f * var_f28);
    var_f26 = (temp_f26_3 * temp_f21_2) + (2.0f * var_f27);
    sp80 = var_f24;
    sp84 = var_f23;
    sp88 = var_f26;
    thVec4LengthSqToW(&sp80);
    var_f21_2 = sp8C;
    block_40:
    __extendsfdf2(var_f21_2);
    var_f22 = var_f20 * dptofp(dpdiv(0xFFC0 << 0x2E, sqrt(__extendsfdf2(var_f21_2))));
    var_f21 = 0;
    sp90 = var_f24;
    sp94 = var_f23;
    sp98 = var_f26;
    sp9C = 0;
    spA0 = sp108;
    spA4 = sp10C;
    spA8 = sp110;
    spAC = 0.0f;
    thVec4DotToWCopy(&sp90, &spA0);
    temp_f20_3 = -spAC;
    if (temp_f20_3 <= 0.0f) {
        goto block_14;
    }
    var_f22_2 = var_f22 * temp_f20_3;
    temp_v0 = sp104 * 2;
    sp104 = temp_v0;
    temp_f21_3 = *var_fp;
    var_fp += 4;
    if (temp_v0 >= 9U) {
        goto block_48;
    }
    switch (sp104)
        ;
    return 0;
    var_f22_2 *= var_f22_2;
    return 0;
    var_f22_2 *= var_f22_2;
    return 0;
    var_f22_2 *= var_f22_2;
    return 0;
    sp104 = sp104 >> 1;
    return 0;
    var_f22_2 *= var_f22_2;
    block_48:
    var_f26 = *((f32 *) (((s8 *) var_s2) + (-0x10)));
    var_f22 = (var_f22_2 * var_f22_2) * temp_f21_3;
    temp_s4 = var_s4 + 4;
    temp_s4_2 = temp_s4 + 4;
    temp_s4_3 = temp_s4_2 + 4;
    var_f21 = (s32) ((*((f32 *) (((s8 *) var_s4) + 0))) + (var_f22 * (*((f32 *) (((s8 *) var_s2) + (-0x30))))));
    var_f24 = *((f32 *) (((s8 *) temp_s4_2) + 4));
    var_f25 = (*((f32 *) (((s8 *) temp_s4) + 4))) + (var_f22 * var_f26);
    var_f23 = (*((f32 *) (((s8 *) temp_s4_3) + 4))) + (var_f22 * var_f24);
    *((f32 *) (((s8 *) temp_s4_3) + 4)) = var_f23;
    temp_s4_4 = (temp_s4_3 + 4) - 4;
    *temp_s4_4 = var_f25;
    temp_s4_5 = temp_s4_4 - 4;
    *temp_s4_5 = (*((f32 *) (((s8 *) var_s4) + 4))) + (var_f22 * (*((f32 *) (((s8 *) var_s2) + (-0x20)))));
    var_s4 = temp_s4_5 - 4;
    *var_s4 = (f32) var_f21;
    goto block_15;
    loop_49:
    temp_a0_4 = var_s3_2 >> 0x1F;
    temp_s3_2 = (var_s3_2 * 2) | temp_a0_4;
    var_s2 = var_s0_2;
    if (temp_a0_4 == 0) {
        goto block_65;
    }
    temp_s6_3 = var_s6 - 4;
    var_s2_2 = 0;
    *temp_s6_3 = var_f27;
    temp_f24_4 = (*((f32 *) (((s8 *) var_s0_2) + 0x20))) - sp108;
    temp_s6_4 = temp_s6_3 - 4;
    *temp_s6_4 = var_f28;
    temp_f23_4 = (*((f32 *) (((s8 *) var_s0_2) + 0x24))) - sp10C;
    temp_s6_5 = temp_s6_4 - 4;
    *((f32 *) (((s8 *) temp_s6_5) + 0)) = var_f29;
    temp_f26_4 = (*((f32 *) (((s8 *) var_s0_2) + 0x28))) - sp110;
    spC0 = *((f32 *) (((s8 *) var_s0_2) + 0x2C));
    spC4 = *((f32 *) (((s8 *) var_s0_2) + 0x30));
    spC8 = *((f32 *) (((s8 *) var_s0_2) + 0x34));
    spB0 = temp_f24_4;
    spB4 = temp_f23_4;
    spB8 = temp_f26_4;
    spBC = 0.0f;
    spCC = 0.0f;
    thVec4DotToW(&spB0, &spC0);
    var_f29 = *((f32 *) (((s8 *) temp_s6_5) + 0));
    temp_s6_6 = temp_s6_5 + 4;
    var_f28 = *((f32 *) (((s8 *) temp_s6_5) + 4));
    var_f27 = *((f32 *) (((s8 *) temp_s6_6) + 4));
    spD0 = temp_f24_4;
    var_s6 = (temp_s6_6 + 4) + 4;
    spD4 = temp_f23_4;
    spD8 = temp_f26_4;
    spDC = 0.0f;
    spEC = spCC;
    spE0 = var_f29;
    spE4 = var_f28;
    spE8 = var_f27;
    thVec4DotToW(&spD0, &spE0);
    spF0 = temp_f24_4;
    spF4 = temp_f23_4;
    spF8 = temp_f26_4;
    var_f26 = 0.0f;
    spFC = 0.0f;
    thVec4LengthSqToW(&spF0);
    var_f24 = *((f32 *) (((s8 *) var_s0_2) + 0x38));
    var_f22 = spFC;
    var_f23 = *((f32 *) (((s8 *) var_s0_2) + 0x3C));
    __extendsfdf2(var_f22);
    var_f21 = (s32) dptofp(dpdiv(0xFFC0 << 0x2E, sqrt(__extendsfdf2(var_f22))));
    if (!(spEC > 0.0f)) {
        goto block_52;
    }
    var_s2_2 = 2;
    block_52:
    var_v0_2 = 1;
    if (var_f22 < var_f23) {
        goto block_54;
    }
    var_v0_2 = 0;
    block_54:
    temp_f20_4 = (-spCC) * ((f32) var_f21);
    var_f25 = spEC * ((f32) var_f21);
    var_a0_2 = 1;
    if (var_f24 < temp_f20_4) {
        goto block_56;
    }
    var_a0_2 = 0;
    block_56:
    var_s5 = (f32 *) (((var_s2_2 | var_v0_2) * 2) | var_a0_2);
    if (var_s5 != ((f32 *) 7)) {
        goto block_58;
    }
    goto block_60;
    block_58:
    var_s2 = var_s0_2 + 0x60;
    var_v1 = var_s2;
    goto block_66;
    block_60:
    if (var_f22 < (*((f32 *) (((s8 *) var_s0_2) + 0x40)))) {
        goto block_62;
    }
    var_f25 *= (var_f22 - var_f23) * (*((f32 *) (((s8 *) (var_s0_2 + 0x44)) + (-0x2C))));
    block_62:
    if ((*((f32 *) (((s8 *) var_s0_2) + 0x44))) < temp_f20_4) {
        goto block_64;
    }
    var_f25 *= (temp_f20_4 - var_f24) * (*((f32 *) (((s8 *) (var_s0_2 + 0x48)) + (-0x2C))));
    block_64:
    var_v1 = var_s0_2 + 0x60;
    var_s2 = var_s0_2 + 0x5C;
    var_f24 = *((f32 *) (((s8 *) var_s4) + 0xC));
    var_f22 = var_f25 * (*((f32 *) (((s8 *) var_s4) + 0)));
    var_f26 = *((f32 *) (((s8 *) var_s0_2) + 0x50));
    var_f23 = var_f24;
    temp_f0_2 = var_f25 * var_f26;
    sp100 += var_f25 * (*((f32 *) (((s8 *) var_s0_2) + 0x48)));
    temp_s4_6 = (var_s4 + 0xC) - 4;
    var_f30 += var_f25 * (*((f32 *) (((s8 *) var_s0_2) + 0x4C)));
    var_f25 = *temp_s4_6;
    var_f31 += temp_f0_2;
    var_s4 = temp_s4_6 - 8;
    var_f21 = (s32) (*var_s4);
    goto block_66;
    block_65:
    var_v1 = var_s0_2 + 0x60;
    block_66:
    temp_a0_5 = temp_s3_2 >> 0x1F;
    var_s3_2 = (temp_s3_2 * 2) | temp_a0_5;
    var_s0_2 = var_v1;
    if (temp_a0_5 == 0) {
        goto loop_49;
    }
    block_67:
    *((f32 **) (((s8 *) arg0) + 0)) = var_s5;
    *((f32 *) (((s8 *) arg0) + 0x5C)) = (f32) (*temp_fp);
    *((f32 **) (((s8 *) arg0) + 4)) = var_s2;
    *((u32 *) (((s8 *) arg0) + 8)) = var_s3_2;
    *((f32 **) (((s8 *) arg0) + 0xC)) = temp_fp;
    *((f32 **) (((s8 *) arg0) + 0x10)) = var_s0_2;
    *((f32 **) (((s8 *) arg0) + 0x14)) = var_s4;
    *((f32 **) (((s8 *) arg0) + 0x18)) = var_s6;
    *((f32 *) (((s8 *) arg0) + 0x20)) = var_f22;
    *((u32 *) (((s8 *) arg0) + 0x1C)) = sp104;
    *((f32 *) (((s8 *) arg0) + 0x28)) = var_f30;
    *((f32 *) (((s8 *) arg0) + 0x2C)) = var_f31;
    *((f32 *) (((s8 *) arg0) + 0x30)) = var_f24;
    *((f32 *) (((s8 *) arg0) + 0x34)) = var_f23;
    *((f32 *) (((s8 *) arg0) + 0x38)) = var_f26;
    *((s32 *) (((s8 *) arg0) + 0x3C)) = var_f21;
    *((f32 *) (((s8 *) arg0) + 0x40)) = var_f29;
    *((f32 *) (((s8 *) arg0) + 0x44)) = var_f28;
    *((f32 *) (((s8 *) arg0) + 0x48)) = var_f27;
    *((f32 *) (((s8 *) arg0) + 0x4C)) = var_f25;
    *((f32 *) (((s8 *) arg0) + 0x24)) = sp100;
    *((f32 *) (((s8 *) arg0) + 0x50)) = sp108;
    *((f32 *) (((s8 *) arg0) + 0x54)) = sp10C;
    *((f32 *) (((s8 *) arg0) + 0x58)) = sp110;
    return;
}
