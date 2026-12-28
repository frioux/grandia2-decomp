/* Parked: score 5086. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 D_00165DF8;
extern s32 D_00169318;
extern u8 *gItems;
extern s32 TextRender();
extern s32 func_00117700();
extern u8 *gPartyMoves;

void func_0013EE38(void) {
    s32 *var_s1;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_s0_2;
    s32 temp_s0_4;
    s32 temp_s3;
    s32 temp_s4;
    s32 temp_s4_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_s0;
    u8 *temp_s0;
    u8 *temp_s0_3;
    u8 *temp_s2;
    u8 *temp_s3_2;
    u8 *temp_s3_3;
    u8 *var_s4;
    u8 *var_s5;
    u16 temp_new;
    temp_s2 = *((void **) 0x1703C0);
    *((s32 *) (((u8 *) temp_s2) + 0x7C0)) = 4;
    *((s32 *) (((u8 *) temp_s2) + 0x18)) = (s32) ((*((s32 *) (((u8 *) temp_s2) + 0x18))) ^ 1);
    (*((s32 (**)()) 0x100A14))(temp_s2 + 0x48, 4);
    var_s0 = (*((s32 *) (((u8 *) temp_s2) + 0x18))) * 6;
    temp_new = (*((s32 *) 0x170004)) * 4;
    temp_a0 = temp_new;
    temp_a1 = *((s32 *) (((u8 *) temp_a0) + 0x170008));
    temp_v0 = (*((s32 *) (((u8 *) (temp_s2 + temp_a0)) + 0x24))) - temp_a1;
    var_s1 = temp_s2 + ((temp_a1 * 4) + 0x180);
    temp_s3 = (temp_v0 <= 5) ? (temp_v0 + var_s0) : (var_s0 + 6);
    if ((*((s32 *) 0x1703C8)) == 0) {
        if (var_s0 < temp_s3) {
            var_s5 = temp_s2 + 0x40;
            var_s4 = temp_s2 + 0x180;
            do {
                temp_a1_2 = var_s0;
                temp_a0_2 = (*var_s1) * 0x50;
                var_s0 += 1;
                var_s1 += 4;
                TextRender(gItems + temp_a0_2, temp_a1_2, 0x112);
            }
            while (var_s0 < temp_s3);
        } else {
            goto block_12;
        }
    } else {
        var_s5 = temp_s2 + 0x40;
        if (var_s0 < temp_s3) {
            do {
                temp_a0_3 = *var_s1;
                if (temp_a0_3 == 0) {
                    TextRender(&D_00169318, var_s0, 0x14);
                } else {
                    TextRender((gPartyMoves + (temp_a0_3 * 0x6C)) + 2, var_s0, 0x112);
                }
                var_s0 += 1;
                var_s1 += 4;
            }
            while (var_s0 < temp_s3);
            var_s4 = temp_s2 + 0x180;
        } else {
            block_12:
            var_s5 = temp_s2 + 0x40;
            var_s4 = temp_s2 + 0x180;
        }
    }
    (*((s32 (**)()) 0x100A14))(var_s5);
    if ((*((s32 *) 0x1703C8)) == 0) {
        temp_s3_2 = gItems + ((*(var_s4 + ((*((s32 *) (((u8 *) temp_new) + 0x17001C))) * 4))) * 0x50);
        temp_s0 = temp_s3_2 + 0x12;
        temp_v0_2 = func_00117700(temp_s0, 0x28, 0xF0);
        temp_a2 = temp_v0_2 - 1;
        temp_s4 = temp_v0_2 + 0x12;
        TextRender(temp_s0, (*((s32 *) (((u8 *) temp_s2) + 0x18))) * 2, (((*(temp_s0 + temp_a2)) ^ 0x7C) != 0) ? (temp_v0_2 | 0x100) : (temp_a2 | 0x100));
        TextRender(temp_s3_2 + temp_s4, ((*((s32 *) (((u8 *) temp_s2) + 0x18))) * 2) | 1, (0x28 - temp_v0_2) | 0x100);
        var_a1 = 0;
        if (((u8) (*((u8 *) (((u8 *) temp_s3_2) + 0x39)))) < 0x21U) {
            do {
                var_a1 += 1;
            }
            while (((u8) (*(temp_s0 + (0x27 - var_a1)))) < 0x21U);
        }
        temp_s0_2 = (0x28 - var_a1) - temp_v0_2;
        if (func_00117700(temp_s3_2 + temp_s4, temp_s0_2, 0xF0) >= temp_s0_2) {
            goto block_29;
        }
        goto block_28;
    }
    temp_a0_4 = *(var_s4 + ((*((s32 *) (((u8 *) temp_new) + 0x17001C))) * 4));
    if (temp_a0_4 > 0) {
        temp_s3_3 = gPartyMoves + (temp_a0_4 * 0x6C);
        temp_s0_3 = temp_s3_3 + 0x44;
        temp_v0_3 = func_00117700(temp_s0_3, 0x28, 0xF0);
        temp_a2_2 = temp_v0_3 - 1;
        temp_s4_2 = temp_v0_3 + 0x44;
        TextRender(temp_s0_3, (*((s32 *) (((u8 *) temp_s2) + 0x18))) * 2, (((*(temp_s0_3 + temp_a2_2)) ^ 0x7C) != 0) ? (temp_v0_3 | 0x100) : (temp_a2_2 | 0x100));
        TextRender(temp_s3_3 + temp_s4_2, ((*((s32 *) (((u8 *) temp_s2) + 0x18))) * 2) | 1, (0x28 - temp_v0_3) | 0x100);
        var_a1_2 = 0;
        if (((u8) (*((u8 *) (((u8 *) temp_s3_3) + 0x6B)))) < 0x21U) {
            do {
                var_a1_2 += 1;
            }
            while (((u8) (*(temp_s0_3 + (0x27 - var_a1_2)))) < 0x21U);
        }
        temp_s0_4 = (0x28 - var_a1_2) - temp_v0_3;
        if (func_00117700(temp_s3_3 + temp_s4_2, temp_s0_4, 0xF0) < temp_s0_4) {
            block_28:
            D_00165DF8 = 1;
            return;
        }
        block_29:
        D_00165DF8 = 0;
    }
}
