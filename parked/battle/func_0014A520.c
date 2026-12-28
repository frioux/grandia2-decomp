/* Parked: score 24933. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 D_00161B00;
extern s32 D_00161B10;
extern s32 D_00165E48;
extern s32 D_00165E78;
extern s32 D_00165EA8;
extern s32 D_00165ED8;
extern s32 D_00165F38;
extern s32 D_00165F68;
extern s32 D_00165F98;
extern s32 D_00165FC8;
extern s32 D_00165FF8;
extern s32 D_00166058;
extern s32 D_00166088;
extern s32 D_001660E8;
extern s32 D_00166128;
extern s32 D_00166138;
extern s32 D_00166158;
extern s32 D_00166168;
extern s32 D_00166178;
extern s32 D_00166188;
extern s32 D_00166198;
extern u8 *gItems;
extern char D_00165F08[];
extern f32 D_00166028[];
extern char D_001660B8[];
extern char D_00166118[];
extern char D_00166148[];
extern s32  func_0014A140();

void func_0014A520(s32 *arg0, void *arg1, void *arg2) {
    s32 sp4;
    s32 *sp8;
    u8 *spC;
    u8 *sp10;
    s32 *sp14;
    s32 *sp18;
    s32 sp1C;
    s32 sp20;
    s32 sp24;
    s32 sp28;
    s32 sp2C;
    s32 sp30;
    s32 sp34;
    s32 sp38;
    s32 sp3C;
    s32 sp40;
    s32 sp44;
    s32 sp48;
    s32 sp4C;
    s32 sp50;
    s32 *sp54;
    s32 sp60;
    s32 *var_a0;
    f32 *temp_v1_10;
    f32 *temp_v1_11;
    f32 *temp_v1_12;
    f32 *temp_v1_13;
    f32 *temp_v1_6;
    f32 *temp_v1_7;
    f32 *temp_v1_9;
    f32 temp_f0;
    s32 *temp_a0_2;
    s32 *temp_a2_2;
    s32 *temp_v1_14;
    s32 *temp_v1_8;
    s32 *var_a0_2;
    s32 *var_t9;
    s32 *var_v1_2;
    s32 temp_a0;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_lo;
    s32 temp_s3;
    s32 temp_t0;
    s32 temp_t1_2;
    s32 temp_t2;
    s32 temp_t3;
    s32 temp_t4;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_15;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_a0_3;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a2;
    s32 var_s0;
    s32 var_s1;
    s32 var_s2;
    s32 var_s4;
    s32 var_s5;
    s32 var_s6;
    s32 var_s7;
    s32 var_t5;
    s32 var_t7;
    s32 var_t8;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v0_8;
    s32 var_v1;
    u8 temp_v0_3;
    u8 temp_v1_5;
    u8 *temp_a1;
    u8 *temp_t1;
    u8 *temp_t6;

    var_t9 = arg0;
    sp10 = arg1 + 0x6C;
    spC = arg1 + 0x54;
    (*(u8 *)((u8 *)(var_t9) + 0x64)) = (s32) (*(u8 *)((u8 *)(var_t9) + 0x64));
    sp14 = arg1 + 0x84;
    sp18 = arg1 + 0xA0;
    (*(s32 *)((u8 *)(arg1) + 0xC)) = (s32) (*(s16 *)((u8 *)(arg2) + 0x1C));
    (*(s32 *)((u8 *)(arg1) + 0x14)) = (s32) (*(s16 *)((u8 *)(arg2) + 0x20));
    (*(s32 *)((u8 *)(arg1) + 0x1C)) = (s32) (*(s16 *)((u8 *)(arg2) + 0x24));
    (*(s32 *)((u8 *)(arg1) + 0x2C)) = (s32) (*(s16 *)((u8 *)(arg2) + 0x28));
    (*(s32 *)((u8 *)(arg1) + 0x30)) = (s32) (*(s16 *)((u8 *)(arg2) + 0x2A));
    (*(s32 *)((u8 *)(arg1) + 0x34)) = (s32) (*(s16 *)((u8 *)(arg2) + 0x2C));
    (*(s32 *)((u8 *)(arg1) + 0x38)) = (s32) (*(s16 *)((u8 *)(arg2) + 0x2E));
    (*(s32 *)((u8 *)(arg1) + 0x24)) = (s32) (*(s16 *)((u8 *)(arg2) + 0x30));
    (*(s32 *)((u8 *)(arg1) + 0x94)) = 0;
    (*(s32 *)((u8 *)(arg1) + 0x28)) = (s32) (*(s16 *)((u8 *)(arg2) + 0x32));
    (*(s32 *)((u8 *)(arg1) + 0x90)) = 0;
    (*(s32 *)((u8 *)(arg1) + 0x8C)) = 0;
    (*(s32 *)((u8 *)(arg1) + 0x88)) = 0;
    sp4 = 0;
    (*(s32 *)((u8 *)(arg1) + 0x84)) = 0;
    (*(s32 *)((u8 *)(arg1) + 0x98)) = 0;
    (*(s32 *)((u8 *)(arg1) + 0xBC)) = 0;
    (*(s32 *)((u8 *)(arg1) + 0xB8)) = 0;
    sp54 = arg1 + 0x3C;
    (*(s32 *)((u8 *)(arg1) + 0xB4)) = 0;
    (*(s32 *)((u8 *)(arg1) + 0xB0)) = 0;
    (*(s32 *)((u8 *)(arg1) + 0xAC)) = 0;
    (*(s32 *)((u8 *)(arg1) + 0xA8)) = 0;
    (*(s32 *)((u8 *)(arg1) + 0xA4)) = 0;
    (*(s32 *)((u8 *)(arg1) + 0xA0)) = 0;
    (*(s32 *)((u8 *)(arg1) + 0x120)) = 2;
    (*(s32 *)((u8 *)(arg1) + 0xC0)) = 0;
    temp_a1 = D_00161B00 + ((*(*(s32 **)((u8 *)(var_t9) + 0x120)) * 0x50) - 0x50);
    (*(f32 *)((u8 *)(arg1) + 0xC8)) = (f32) ((f32) (0x64 - (*(u8 *)((u8 *)(temp_a1) + 0x31))) / 100.0f);
    (*(s32 *)((u8 *)(arg1) + 0xD4)) = (s32) (*(u8 *)((u8 *)(temp_a1) + 0x2F));
    (*(s32 *)((u8 *)(arg1) + 0xD8)) = (s32) (*(u8 *)((u8 *)(temp_a1) + 0x30));
    temp_v1 = (*(s32 *)((u8 *)(var_t9) + 0)) * 4;
    *(temp_v1 + &D_00165E78) = 0;
    *(temp_v1 + &D_00165E48) = 1.0f;
    temp_v0 = (*(s32 *)((u8 *)(var_t9) + 0)) * 4;
    *(temp_v0 + D_00165F08) = 0;
    *(temp_v0 + &D_00165EA8) = 0;
    *(temp_v0 + &D_00165ED8) = 0;
    *(((*(s32 *)((u8 *)(var_t9) + 0)) * 4) + &D_00165F38) = 0;
    *(((*(s32 *)((u8 *)(var_t9) + 0)) * 4) + &D_00165F68) = 0;
    *(((*(s32 *)((u8 *)(var_t9) + 0)) * 4) + &D_00165F98) = 0;
    *(((*(s32 *)((u8 *)(var_t9) + 0)) * 4) + &D_00165FC8) = 0;
    temp_v1_2 = (*(s32 *)((u8 *)(var_t9) + 0));
    temp_v1_3 = temp_v1_2 * 4;
    *(temp_v1_3 + D_001660B8) = 0;
    *(temp_v1_3 + &D_00166058) = 1.0f;
    *(temp_v1_3 + &D_00165FF8) = 0;
    temp_a0 = (*(s32 *)((u8 *)(var_t9) + 0)) * 4;
    D_00166028[temp_v1_2] = 1.0f;
    *(temp_v1_3 + &D_00166088) = 0;
    *(temp_a0 + &D_001660E8) = 0;
    *(temp_a0 + &D_00166178) = 0;
    *(temp_a0 + D_00166118) = 0;
    *(temp_a0 + &D_00166128) = 0;
    *(temp_a0 + &D_00166138) = 0;
    *(((*(s32 *)((u8 *)(var_t9) + 0)) * 4) + &D_00166188) = 0;
    *(temp_a0 + D_00166148) = 0;
    *(temp_a0 + &D_00166158) = 0;
    *(temp_a0 + &D_00166168) = 0;
    *(((*(s32 *)((u8 *)(var_t9) + 0)) * 4) + &D_00166198) = 0;
    var_t8 = (*(s32 *)((u8 *)(arg1) + 0x2C));
    var_s7 = (*(s32 *)((u8 *)(arg1) + 0x30));
    var_s6 = (*(s32 *)((u8 *)(arg1) + 0x34));
    var_s5 = (*(s32 *)((u8 *)(arg1) + 0x38));
    do {
        temp_v1_4 = *sp54;
        if (temp_v1_4 > 0) {
            temp_t1 = gItems + (*(s32 *)((u8 *)(((temp_v1_4 * 0x50) + gItems)) + 0x44));
            (*(s32 *)((u8 *)(arg1) + 0x2C)) = (s32) (var_t8 + (*(s16 *)((u8 *)(temp_t1) + 2)));
            (*(s32 *)((u8 *)(arg1) + 0x30)) = (s32) (var_s7 + (*(s16 *)((u8 *)(temp_t1) + 4)));
            (*(s32 *)((u8 *)(arg1) + 0x34)) = (s32) (var_s6 + (*(s16 *)((u8 *)(temp_t1) + 6)));
            (*(s32 *)((u8 *)(arg1) + 0x38)) = (s32) (var_s5 + (*(s16 *)((u8 *)(temp_t1) + 8)));
            if (sp4 > 0) {
                (*(s32 *)((u8 *)(arg1) + 0x84)) = (s32) ((*(s32 *)((u8 *)(arg1) + 0x84)) + (*(s8 *)((u8 *)(temp_t1) + 0xB)));
                (*(s32 *)((u8 *)(arg1) + 0x88)) = (s32) ((*(s32 *)((u8 *)(arg1) + 0x88)) + (*(s8 *)((u8 *)(temp_t1) + 0xC)));
                (*(s32 *)((u8 *)(arg1) + 0x8C)) = (s32) ((*(s32 *)((u8 *)(arg1) + 0x8C)) + (*(s8 *)((u8 *)(temp_t1) + 0xD)));
                (*(s32 *)((u8 *)(arg1) + 0x90)) = (s32) ((*(s32 *)((u8 *)(arg1) + 0x90)) + (*(s8 *)((u8 *)(temp_t1) + 0xE)));
                (*(s32 *)((u8 *)(arg1) + 0x94)) = (s32) ((*(s32 *)((u8 *)(arg1) + 0x94)) + (*(s8 *)((u8 *)(temp_t1) + 0xF)));
                (*(s32 *)((u8 *)(arg1) + 0x98)) = (s32) ((*(s32 *)((u8 *)(arg1) + 0x98)) | (*(s8 *)((u8 *)(temp_t1) + 0x10)));
            }
            (*(s32 *)((u8 *)(arg1) + 0xA0)) = (s32) ((*(s32 *)((u8 *)(arg1) + 0xA0)) + (*(s8 *)((u8 *)(temp_t1) + 0x12)));
            (*(s32 *)((u8 *)(arg1) + 0xA4)) = (s32) ((*(s32 *)((u8 *)(arg1) + 0xA4)) + (*(s8 *)((u8 *)(temp_t1) + 0x13)));
            (*(s32 *)((u8 *)(arg1) + 0xA8)) = (s32) ((*(s32 *)((u8 *)(arg1) + 0xA8)) + (*(s8 *)((u8 *)(temp_t1) + 0x14)));
            (*(s32 *)((u8 *)(arg1) + 0xAC)) = (s32) ((*(s32 *)((u8 *)(arg1) + 0xAC)) + (*(s8 *)((u8 *)(temp_t1) + 0x15)));
            (*(s32 *)((u8 *)(arg1) + 0xB0)) = (s32) ((*(s32 *)((u8 *)(arg1) + 0xB0)) + (*(s8 *)((u8 *)(temp_t1) + 0x16)));
            (*(s32 *)((u8 *)(arg1) + 0xB4)) = (s32) ((*(s32 *)((u8 *)(arg1) + 0xB4)) + (*(s8 *)((u8 *)(temp_t1) + 0x17)));
            (*(s32 *)((u8 *)(arg1) + 0xB8)) = (s32) ((*(s32 *)((u8 *)(arg1) + 0xB8)) + (*(s8 *)((u8 *)(temp_t1) + 0x18)));
            (*(s32 *)((u8 *)(arg1) + 0xBC)) = (s32) ((*(s32 *)((u8 *)(arg1) + 0xBC)) + (*(s8 *)((u8 *)(temp_t1) + 0x19)));
            temp_v0_3 = (*(u8 *)((u8 *)(temp_t1) + 0x1A));
            if (temp_v0_3 != 0) {
                sp60 = (s32) var_t9;
                func_0014A140(var_t9, arg1, (s32) temp_v0_3);
                var_t8 = (*(s32 *)((u8 *)(arg1) + 0x2C));
                var_s7 = (*(s32 *)((u8 *)(arg1) + 0x30));
                var_s6 = (*(s32 *)((u8 *)(arg1) + 0x34));
                var_s5 = (*(s32 *)((u8 *)(arg1) + 0x38));
            } else {
                var_t8 = (*(s32 *)((u8 *)(arg1) + 0x2C));
                var_s7 = (*(s32 *)((u8 *)(arg1) + 0x30));
                var_s6 = (*(s32 *)((u8 *)(arg1) + 0x34));
                var_s5 = (*(s32 *)((u8 *)(arg1) + 0x38));
            }
        }
        temp_v0_2 = sp4 + 1;
        sp4 = temp_v0_2;
        sp54 += 4;
    } while (temp_v0_2 < 5);
    var_s1 = (*(s32 *)((u8 *)(arg1) + 0xC));
    var_a2 = 0;
    var_s4 = (*(s32 *)((u8 *)(arg1) + 0x14));
    var_s0 = (*(s32 *)((u8 *)(arg1) + 0x1C));
    var_s2 = (*(s32 *)((u8 *)(arg1) + 0x24));
    var_t7 = (*(s32 *)((u8 *)(arg1) + 0x28));
    do {
        temp_s3 = var_a2 * 4;
        temp_a1_2 = *(sp10 + temp_s3);
        if (temp_a1_2 > 0) {
            var_a1 = temp_a1_2 - 1;
            var_t5 = 1;
            temp_t6 = D_00161B10 + (*(spC + temp_s3) * 0x68);
            if (var_a1 > 0) {
                sp50 = var_a2 + 1;
                sp1C = (*(s32 *)((u8 *)(arg1) + 0x84));
                sp20 = (*(s32 *)((u8 *)(arg1) + 0x88));
                sp24 = (*(s32 *)((u8 *)(arg1) + 0x8C));
                sp28 = (*(s32 *)((u8 *)(arg1) + 0x90));
                sp2C = (*(s32 *)((u8 *)(arg1) + 0x94));
                sp30 = (*(s32 *)((u8 *)(arg1) + 0xA0));
                sp34 = (*(s32 *)((u8 *)(arg1) + 0xA4));
                sp38 = (*(s32 *)((u8 *)(arg1) + 0xA8));
                sp3C = (*(s32 *)((u8 *)(arg1) + 0xAC));
                sp40 = (*(s32 *)((u8 *)(arg1) + 0xB0));
                sp44 = (*(s32 *)((u8 *)(arg1) + 0xB4));
                sp48 = (*(s32 *)((u8 *)(arg1) + 0xB8));
                sp4C = (*(s32 *)((u8 *)(arg1) + 0xBC));
                do {
                    var_t5 *= 2;
                    var_a1 -= 1;
                } while (var_a1 > 0);
            } else {
                sp50 = var_a2 + 1;
                sp1C = (*(s32 *)((u8 *)(arg1) + 0x84));
                sp20 = (*(s32 *)((u8 *)(arg1) + 0x88));
                sp24 = (*(s32 *)((u8 *)(arg1) + 0x8C));
                sp28 = (*(s32 *)((u8 *)(arg1) + 0x90));
                sp2C = (*(s32 *)((u8 *)(arg1) + 0x94));
                sp30 = (*(s32 *)((u8 *)(arg1) + 0xA0));
                sp34 = (*(s32 *)((u8 *)(arg1) + 0xA4));
                sp38 = (*(s32 *)((u8 *)(arg1) + 0xA8));
                sp3C = (*(s32 *)((u8 *)(arg1) + 0xAC));
                sp40 = (*(s32 *)((u8 *)(arg1) + 0xB0));
                sp44 = (*(s32 *)((u8 *)(arg1) + 0xB4));
                sp48 = (*(s32 *)((u8 *)(arg1) + 0xB8));
                sp4C = (*(s32 *)((u8 *)(arg1) + 0xBC));
            }
            sp8 = sp10 + temp_s3;
            var_s1 += (s16) (*(u16 *)((u8 *)(temp_t6) + 0x14)) * var_t5;
            (*(s32 *)((u8 *)(arg1) + 0xC)) = var_s1;
            temp_lo = (s32) (((s16) (*(u16 *)((u8 *)(temp_t6) + 0x3E)) * (*sp8 - 1)) + 0x64) / 100;
            temp_a2 = ((s16) (*(u16 *)((u8 *)(temp_t6) + 0x16)) * temp_lo) + var_s4;
            (*(s32 *)((u8 *)(arg1) + 0x14)) = temp_a2;
            temp_a3 = ((s16) (*(u16 *)((u8 *)(temp_t6) + 0x18)) * temp_lo) + var_s0;
            (*(s32 *)((u8 *)(arg1) + 0x1C)) = temp_a3;
            temp_t0 = ((s16) (*(u16 *)((u8 *)(temp_t6) + 0x1A)) * temp_lo) + var_t8;
            (*(s32 *)((u8 *)(arg1) + 0x2C)) = temp_t0;
            temp_t1_2 = ((s16) (*(u16 *)((u8 *)(temp_t6) + 0x1C)) * temp_lo) + var_s7;
            (*(s32 *)((u8 *)(arg1) + 0x30)) = temp_t1_2;
            temp_t2 = ((s16) (*(u16 *)((u8 *)(temp_t6) + 0x1E)) * temp_lo) + var_s6;
            (*(s32 *)((u8 *)(arg1) + 0x34)) = temp_t2;
            temp_a1_3 = ((s16) (*(u16 *)((u8 *)(temp_t6) + 0x20)) * temp_lo) + var_s5;
            (*(s32 *)((u8 *)(arg1) + 0x38)) = temp_a1_3;
            temp_t3 = ((s16) (*(u16 *)((u8 *)(temp_t6) + 0x22)) * temp_lo) + var_s2;
            (*(s32 *)((u8 *)(arg1) + 0x24)) = temp_t3;
            temp_t4 = ((s16) (*(u16 *)((u8 *)(temp_t6) + 0x24)) * temp_lo) + var_t7;
            (*(s32 *)((u8 *)(arg1) + 0x28)) = temp_t4;
            (*(s32 *)((u8 *)(arg1) + 0x84)) = (s32) (sp1C + ((*(s8 *)((u8 *)(temp_t6) + 0x26)) * temp_lo));
            (*(s32 *)((u8 *)(arg1) + 0x88)) = (s32) (sp20 + ((*(s8 *)((u8 *)(temp_t6) + 0x27)) * temp_lo));
            (*(s32 *)((u8 *)(arg1) + 0x8C)) = (s32) (sp24 + ((*(s8 *)((u8 *)(temp_t6) + 0x28)) * temp_lo));
            (*(s32 *)((u8 *)(arg1) + 0x90)) = (s32) (sp28 + ((*(s8 *)((u8 *)(temp_t6) + 0x29)) * temp_lo));
            (*(s32 *)((u8 *)(arg1) + 0x94)) = (s32) (sp2C + ((*(s8 *)((u8 *)(temp_t6) + 0x2A)) * temp_lo));
            (*(s32 *)((u8 *)(arg1) + 0xA0)) = (s32) (sp30 + ((*(s8 *)((u8 *)(temp_t6) + 0x2B)) * temp_lo));
            (*(s32 *)((u8 *)(arg1) + 0xA4)) = (s32) (sp34 + ((*(s8 *)((u8 *)(temp_t6) + 0x2C)) * temp_lo));
            (*(s32 *)((u8 *)(arg1) + 0xA8)) = (s32) (sp38 + ((*(s8 *)((u8 *)(temp_t6) + 0x2D)) * temp_lo));
            (*(s32 *)((u8 *)(arg1) + 0xAC)) = (s32) (sp3C + ((*(s8 *)((u8 *)(temp_t6) + 0x2E)) * temp_lo));
            (*(s32 *)((u8 *)(arg1) + 0xB0)) = (s32) (sp40 + ((*(s8 *)((u8 *)(temp_t6) + 0x2F)) * temp_lo));
            (*(s32 *)((u8 *)(arg1) + 0xB4)) = (s32) (sp44 + ((*(s8 *)((u8 *)(temp_t6) + 0x30)) * temp_lo));
            (*(s32 *)((u8 *)(arg1) + 0xB8)) = (s32) (sp48 + ((*(s8 *)((u8 *)(temp_t6) + 0x31)) * temp_lo));
            (*(s32 *)((u8 *)(arg1) + 0xBC)) = (s32) (sp4C + ((*(s8 *)((u8 *)(temp_t6) + 0x32)) * temp_lo));
            temp_v1_5 = (*(u8 *)((u8 *)(temp_t6) + 0x33));
            switch (temp_v1_5) {                    
            case 11:
                temp_a2_2 = sp10 + temp_s3;
                var_t8 = (*(s32 *)((u8 *)(arg1) + 0x2C));
                var_s7 = (*(s32 *)((u8 *)(arg1) + 0x30));
                var_s6 = (*(s32 *)((u8 *)(arg1) + 0x34));
                var_s5 = (*(s32 *)((u8 *)(arg1) + 0x38));
                (*(s32 *)((u8 *)(arg1) + 0xD4)) = (s32) ((*(s32 *)((u8 *)(arg1) + 0xD4)) + (*temp_a2_2 * 5));
                var_s1 = (*(s32 *)((u8 *)(arg1) + 0xC));
                var_s4 = (*(s32 *)((u8 *)(arg1) + 0x14));
                var_s0 = (*(s32 *)((u8 *)(arg1) + 0x1C));
                var_s2 = (*(s32 *)((u8 *)(arg1) + 0x24));
                var_t7 = (*(s32 *)((u8 *)(arg1) + 0x28));
                (*(s32 *)((u8 *)(arg1) + 0xD8)) = (s32) ((*(s32 *)((u8 *)(arg1) + 0xD8)) + (*temp_a2_2 * 0xF));
                break;
            case 12:
                var_t8 = (*(s32 *)((u8 *)(arg1) + 0x2C));
                temp_v1_6 = (*var_t9 * 4) + D_00166118;
                var_s7 = (*(s32 *)((u8 *)(arg1) + 0x30));
                var_s6 = (*(s32 *)((u8 *)(arg1) + 0x34));
                var_s5 = (*(s32 *)((u8 *)(arg1) + 0x38));
                var_s1 = (*(s32 *)((u8 *)(arg1) + 0xC));
                var_s4 = (*(s32 *)((u8 *)(arg1) + 0x14));
                var_s0 = (*(s32 *)((u8 *)(arg1) + 0x1C));
                *temp_v1_6 += (f32) *(sp10 + temp_s3) * 0.2f;
block_37:
                var_s2 = (*(s32 *)((u8 *)(arg1) + 0x24));
                var_t7 = (*(s32 *)((u8 *)(arg1) + 0x28));
                break;
            case 13:
                temp_v1_7 = (*var_t9 * 4) + &D_00165E48;
                temp_f0 = *temp_v1_7 - ((f32) *(sp10 + temp_s3) * 0.1f);
                *temp_v1_7 = temp_f0;
                if (temp_f0 < 0.0f) {
                    *temp_v1_7 = 0.0f;
                }
block_35:
                var_t8 = (*(s32 *)((u8 *)(arg1) + 0x2C));
                var_s7 = (*(s32 *)((u8 *)(arg1) + 0x30));
                var_s6 = (*(s32 *)((u8 *)(arg1) + 0x34));
block_36:
                var_s5 = (*(s32 *)((u8 *)(arg1) + 0x38));
                var_s1 = (*(s32 *)((u8 *)(arg1) + 0xC));
                var_s4 = (*(s32 *)((u8 *)(arg1) + 0x14));
                var_s0 = (*(s32 *)((u8 *)(arg1) + 0x1C));
                goto block_37;
            case 14:
                temp_v1_8 = (*var_t9 * 4) + &D_00165E78;
                *temp_v1_8 += *(sp10 + temp_s3);
                goto block_35;
            case 15:
                var_t8 = (*(s32 *)((u8 *)(arg1) + 0x2C));
                var_s7 = (*(s32 *)((u8 *)(arg1) + 0x30));
                var_s6 = (*(s32 *)((u8 *)(arg1) + 0x34));
                temp_v1_9 = (*var_t9 * 4) + &D_00166128;
                var_s5 = (*(s32 *)((u8 *)(arg1) + 0x38));
                var_s1 = (*(s32 *)((u8 *)(arg1) + 0xC));
                var_s4 = (*(s32 *)((u8 *)(arg1) + 0x14));
                var_s0 = (*(s32 *)((u8 *)(arg1) + 0x1C));
                *temp_v1_9 += (f32) *(sp10 + temp_s3) * 0.2f;
                goto block_37;
            case 16:
                var_t8 = (*(s32 *)((u8 *)(arg1) + 0x2C));
                temp_v1_10 = (*var_t9 * 4) + &D_00166138;
                var_s7 = (*(s32 *)((u8 *)(arg1) + 0x30));
                var_s6 = (*(s32 *)((u8 *)(arg1) + 0x34));
                var_s5 = (*(s32 *)((u8 *)(arg1) + 0x38));
                var_s1 = (*(s32 *)((u8 *)(arg1) + 0xC));
                var_s4 = (*(s32 *)((u8 *)(arg1) + 0x14));
                var_s0 = (*(s32 *)((u8 *)(arg1) + 0x1C));
                *temp_v1_10 += (f32) *(sp10 + temp_s3) * 0.01f;
                goto block_37;
            case 17:
                var_t8 = (*(s32 *)((u8 *)(arg1) + 0x2C));
                temp_v1_11 = (*var_t9 * 4) + D_00166148;
                var_s7 = (*(s32 *)((u8 *)(arg1) + 0x30));
                var_s6 = (*(s32 *)((u8 *)(arg1) + 0x34));
                var_s5 = (*(s32 *)((u8 *)(arg1) + 0x38));
                var_s1 = (*(s32 *)((u8 *)(arg1) + 0xC));
                var_s4 = (*(s32 *)((u8 *)(arg1) + 0x14));
                var_s0 = (*(s32 *)((u8 *)(arg1) + 0x1C));
                *temp_v1_11 += (f32) *(sp10 + temp_s3) * 0.05f;
                goto block_37;
            case 18:
                var_t8 = (*(s32 *)((u8 *)(arg1) + 0x2C));
                temp_v1_12 = (*var_t9 * 4) + &D_00166158;
                var_s7 = (*(s32 *)((u8 *)(arg1) + 0x30));
                var_s6 = (*(s32 *)((u8 *)(arg1) + 0x34));
                var_s5 = (*(s32 *)((u8 *)(arg1) + 0x38));
                var_s1 = (*(s32 *)((u8 *)(arg1) + 0xC));
                var_s4 = (*(s32 *)((u8 *)(arg1) + 0x14));
                var_s0 = (*(s32 *)((u8 *)(arg1) + 0x1C));
                *temp_v1_12 += (f32) *(sp10 + temp_s3) * 0.05f;
                goto block_37;
            case 19:
                var_t8 = (*(s32 *)((u8 *)(arg1) + 0x2C));
                temp_v1_13 = (*var_t9 * 4) + &D_00166168;
                var_s7 = (*(s32 *)((u8 *)(arg1) + 0x30));
                var_s6 = (*(s32 *)((u8 *)(arg1) + 0x34));
                var_s5 = (*(s32 *)((u8 *)(arg1) + 0x38));
                var_s1 = (*(s32 *)((u8 *)(arg1) + 0xC));
                var_s4 = (*(s32 *)((u8 *)(arg1) + 0x14));
                var_s0 = (*(s32 *)((u8 *)(arg1) + 0x1C));
                *temp_v1_13 += (f32) *(sp10 + temp_s3) * 0.1f;
                goto block_37;
            case 20:
                var_t8 = (*(s32 *)((u8 *)(arg1) + 0x2C));
                var_s7 = (*(s32 *)((u8 *)(arg1) + 0x30));
                var_s6 = (*(s32 *)((u8 *)(arg1) + 0x34));
                (*(s32 *)((u8 *)(arg1) + 0xC0)) = (s32) ((*(s32 *)((u8 *)(arg1) + 0xC0)) + *(sp10 + temp_s3));
                goto block_36;
            case 21:
                temp_a0_2 = (*var_t9 * 4) + &D_00166178;
                *temp_a0_2 += *(sp10 + temp_s3) * 2;
                goto block_35;
            case 22:
                var_a0 = &D_00166188;
                var_a1_2 = *(sp10 + temp_s3) * 0x3E8;
                var_v1 = *var_t9 * 4;
block_31:
                temp_v1_14 = var_v1 + var_a0;
                *temp_v1_14 += var_a1_2;
                goto block_35;
            case 23:
                var_v1 = *var_t9 * 4;
                var_a0 = &D_00166198;
                var_a1_2 = *(sp10 + temp_s3) * 0x3E8;
                goto block_31;
            default: break;
                var_t8 = temp_t0;
                var_s7 = temp_t1_2;
                var_s6 = temp_t2;
                var_s5 = temp_a1_3;
                var_s4 = temp_a2;
                var_s0 = temp_a3;
                var_s2 = temp_t3;
                var_t7 = temp_t4;
                break;
            }
        } else {
            sp50 = var_a2 + 1;
        }
        var_a2 = sp50;
    } while (var_a2 < 6);
    var_v0 = var_s4 < 0x3E8;
    if (var_s1 >= 0x2710) {
        (*(s32 *)((u8 *)(arg1) + 0xC)) = 0x270F;
        var_v0 = var_s4 < 0x3E8;
    }
    var_v0_2 = var_s0 < 0x3E8;
    if (var_v0 == 0) {
        (*(s32 *)((u8 *)(arg1) + 0x14)) = 0x3E7;
        var_v0_2 = var_s0 < 0x3E8;
    }
    var_v0_3 = var_t8 < 0x3E8;
    if (var_v0_2 == 0) {
        (*(s32 *)((u8 *)(arg1) + 0x1C)) = 0x3E7;
        var_v0_3 = var_t8 < 0x3E8;
    }
    var_v0_4 = var_s7 < 0x3E8;
    if (var_v0_3 == 0) {
        (*(s32 *)((u8 *)(arg1) + 0x2C)) = 0x3E7;
        var_v0_4 = var_s7 < 0x3E8;
    }
    var_v0_5 = var_s6 < 0x3E8;
    if (var_v0_4 == 0) {
        (*(s32 *)((u8 *)(arg1) + 0x30)) = 0x3E7;
        var_v0_5 = var_s6 < 0x3E8;
    }
    var_v0_6 = var_s5 < 0x3E8;
    if (var_v0_5 == 0) {
        (*(s32 *)((u8 *)(arg1) + 0x34)) = 0x3E7;
        var_v0_6 = var_s5 < 0x3E8;
    }
    var_v0_7 = var_s2 < 0x3E8;
    if (var_v0_6 == 0) {
        (*(s32 *)((u8 *)(arg1) + 0x38)) = 0x3E7;
        var_v0_7 = var_s2 < 0x3E8;
    }
    var_v0_8 = var_t7 < 0x3E8;
    if (var_v0_7 == 0) {
        (*(s32 *)((u8 *)(arg1) + 0x24)) = 0x3E7;
        var_v0_8 = var_t7 < 0x3E8;
    }
    var_a0_2 = sp14;
    if (var_v0_8 == 0) {
        (*(s32 *)((u8 *)(arg1) + 0x28)) = 0x3E7;
        var_a0_2 = sp14;
    }
    var_a1_3 = 4;
    do {
        temp_v1_15 = *var_a0_2;
        if (temp_v1_15 >= 0xB) {
            *var_a0_2 = 0xA;
        } else if (temp_v1_15 < -0xA) {
            *var_a0_2 = -0xA;
        }
        var_a1_3 -= 1;
        var_a0_2 += 4;
    } while (var_a1_3 >= 0);
    var_v1_2 = sp18;
    var_a0_3 = 7;
    do {
        if (*var_v1_2 >= 0xB) {
            *var_v1_2 = 0xA;
        }
        var_a0_3 -= 1;
        var_v1_2 += 4;
    } while (var_a0_3 >= 0);
}
