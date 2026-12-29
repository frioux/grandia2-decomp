/* score 34465 */
#include "common.h"

extern s32 fptoui();

void *__th_get_polyvtx_buff_pt(s32, s32);
s32 fptoui();
s32 func_00263718(s32, void *, void *, s32);
s32 func_00265BC8(u8 *, u8 *, u8 *, u8 *);
s32 func_00266568(void *, void *, s32, void *);
s32 func_0026A798(void *, s32, s32);
f32 func_0026A9A0(f32, ...);
s32 func_0026AA50(void *, s32, s32);
s32 func_0026AAD0(s32, s32);
s32 func_0026ABA0(void *, void *, s32, void *);
s32 func_0026AC48(void *, void *, s32, s32);
s32 func_0026AEE0(void *, void *, s32, void *);
s32 func_0026B128(void *, s32 *, void *);
s32 scePrintf();
extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;
extern s32 D_002E750C;
extern s32 D_002E7728;
extern s32 D_002E8468;
extern s32 D_840388;
extern s32 D_844E90;
extern s32 D_844F58;
extern s32 D_8458B8;
extern u32 D_00844E88;
extern u32 D_00845988;
extern u32 D_00845984;
extern u32 D_00845980;

void __th_PolygonEntry(void *arg0, s32 arg1, void *arg2, s32 arg3) {
    u8 sp[0x400];
    s32 sp0;
    s32 sp4;
    f32 sp8;
    u8 sp10;
    u8 sp11;
    u8 sp12;
    u8 sp13;
    s32 sp14;
    s32 sp18;
    f32 *temp_v0_5;
    f32 *temp_v0_6;
    f32 temp_f0;
    f32 temp_f0_10;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_6;
    f32 temp_f0_8;
    f32 temp_f0_9;
    f32 var_f21;
    f32 var_f22;
    f32 var_f4;
    s32 *temp_a0_14;
    s32 *temp_a0_3;
    s32 *temp_a0_4;
    s32 *temp_v1_10;
    s32 *temp_v1_2;
    s32 *temp_v1_3;
    s32 *temp_v1_5;
    s32 *temp_v1_6;
    s32 *var_a0;
    s32 *var_a0_2;
    s32 *var_a1;
    s32 temp_a0;
    s32 temp_a0_12;
    s32 temp_a0_13;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a0_7;
    s32 temp_a0_8;
    s32 temp_a0_9;
    s32 temp_a1;
    s32 temp_a1_2;
    u16 temp_a1_4;
    s32 temp_a1_5;
    s32 temp_a1_6;
    s32 temp_f0_5;
    s32 temp_f0_7;
    s32 temp_f1;
    s32 temp_fp;
    s32 temp_s0_3;
    s32 temp_s1_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_7;
    s32 temp_v1_11;
    s32 temp_v1_4;
    s32 temp_v1_7;
    s32 temp_v1_9;
    s32 var_a0_3;
    s32 var_a2_2;
    s32 var_a2_3;
    s32 var_a3;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s5;
    s32 var_t0;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    u32 temp_a0_10;
    u32 temp_a0_2;
    u32 temp_a2;
    u32 temp_a2_2;
    u32 temp_a2_3;
    u32 temp_v0;
    u32 temp_v0_2;
    u16 temp_v1;
    u32 var_a1_2;
    u32 var_a1_3;
    u32 var_a1_4;
    void *temp_a0_11;
    void *temp_a1_3;
    void *temp_a1_7;
    void *temp_a2_4;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_6;
    void *temp_s0_7;
    void *temp_s0_8;
    void *temp_s0_9;
    void *temp_s1;
    void *temp_s1_3;
    void *temp_s1_4;
    void *temp_s2;
    void *temp_s2_2;
    void *temp_v0_10;
    void *temp_v0_11;
    void *temp_v0_12;
    void *temp_v0_8;
    void *temp_v0_9;
    void *temp_v1_8;
    void *var_a2;
    void *var_s0;
    void *var_s0_2;
    void *var_s0_3;
    void *var_s0_4;
    void *var_s1;
    void *var_s1_2;
    void *var_s2;
    void *var_s3;
    void *var_v1;
    temp_v1 = D_00844E88;
    temp_fp = 0;
    var_s3 = arg2;
    sp18 = arg1;
    sp14 = arg3;
    if (temp_v1 >= 0x258U) {
        scePrintf(STR_003FDEB8, temp_v1);
    }
    temp_a1 = D_00844E88 << 5;
    *(temp_a1 + (&D_840388)) = arg0;
    if (arg0 != ((void *) 0)) {
        *((s32 *) (((s8 *) ((&D_840388) + temp_a1)) + 0x14)) = (s32) (*((s32 *) (((s8 *) arg0) + 4)));
    }
    var_a1 = temp_a1 + ((&D_840388) + 0x10);
    *var_a1 = temp_fp | 0x400;
    switch (D_002E8468) {
        case 2:
            var_v0 = temp_fp | 0xC00;
            block_10:
        *var_a1 = var_v0;
            break;
        case 1:
            var_v0 = temp_fp | 0x1400;
            goto block_10;
        case 3:
            var_v0 = temp_fp | 0x1C00;
            goto block_10;
    }
    if (D_002E750C == 0) {
        var_a1 = &D_002E7728;
        *((s32 *) (((s8 *) ((&D_840388) + (D_00844E88 << 5))) + 0x18)) = (s32) D_002E7728;
        D_002E7728 += 1;
    } else {
        *((s32 *) (((s8 *) ((&D_840388) + (D_00844E88 << 5))) + 0x18)) = 0x0FFFFFFF;
    }
    switch (sp18) {
        case 2:
            temp_s0 = (&D_840388) + 0x388;
            temp_s1 = temp_s0 + 4;
            func_0026ABA0((D_00844E88 << 5) + temp_s0, arg0, sp14, var_s3);
            ;
            temp_a0 = D_00844E88 << 5;
            ;
            var_t0 = 0;
            var_a3 = sp14;
            ;
            if (var_a3 > 0) {
            do {
                temp_a0_2 = *((u32 *) (((s8 *) var_a2) + 0x14));
                var_a3 = sp14;
                var_a2 += 0x18;
                var_t0 += 1;
                *((u32 *) (((s8 *) var_a2) + 0x14)) = (u32) (((temp_a0_2 >> 1) & 0xFF000000) | (temp_a0_2 & 0xFFFFFF));
            }
            while (var_t0 < var_a3);
        }
            block_97:
        temp_a2 = D_00844E88;
            temp_a1_2 = temp_a2 << 5;
            *((s32 *) (((s8 *) ((&D_840388) + temp_a1_2)) + 8)) = var_a3;
            if ((sp18 == 5) || (sp18 == 7)) {
            var_a1_2 = D_00845988;
            *((s32 *) (((s8 *) ((&D_840388) + temp_a1_2)) + 0xC)) = 2;
            if (var_a1_2 >= 0x32U) {
                scePrintf(STR_003FDF18, var_a1_2, temp_a2, sp18);
                temp_v0 = D_00845988 - 1;
                D_00845988 = temp_v0;
                var_a1_2 = temp_v0;
            }
            *((var_a1_2 * 4) + (&D_8458B8)) = (D_00844E88 << 5) + (&D_840388);
            D_00845988 = var_a1_2 + 1;
        } else
            if (temp_fp & 2) {
            temp_a2_2 = D_00845984;
            *((s32 *) (((s8 *) ((&D_840388) + temp_a1_2)) + 0xC)) = 1;
            if (temp_a2_2 >= 0x258U) {
                scePrintf(STR_003FDF48, temp_a2_2, temp_a2_2, sp18);
                D_00845984 += 1;
            } else {
                *((temp_a2_2 * 4) + (&D_844F58)) = temp_a1_2 + (&D_840388);
                D_00845984 = temp_a2_2 + 1;
            }
        } else {
            var_a1_3 = D_00845980;
            *((s32 *) (((s8 *) ((&D_840388) + temp_a1_2)) + 0xC)) = 0;
            if (var_a1_3 >= 0x32U) {
                scePrintf(STR_003FDF78, var_a1_3, temp_a2, sp18);
                temp_v0_2 = D_00845980 - 1;
                D_00845980 = temp_v0_2;
                var_a1_3 = temp_v0_2;
            }
            *((var_a1_3 * 4) + (&D_844E90)) = (s32 *) ((D_00844E88 << 5) + ((u8 *) (&D_840388)));
            D_00845980 = var_a1_3 + 1;
        }
            temp_a2_3 = D_00844E88;
            temp_a0_3 = (temp_a2_3 << 5) + ((&D_840388) + 0x10);
            D_00844E88 = temp_a2_3 + 1;
            *temp_a0_3 = ((*temp_a0_3) | (njBlendSrcMode << 0x1C)) | ((njBlendDstMode & 0xF) << 0x18);
            return;
        case 4:
            temp_s0_2 = (&D_840388) + 0x388;
            func_0026ABA0((D_00844E88 << 5) + temp_s0_2, arg0, sp14, var_s3);
            temp_v0_3 = D_00844E88 << 5;
            temp_a0_4 = temp_v0_3 + (temp_s0_2 + 0x10);
            temp_a1_3 = temp_s0_2 + temp_v0_3;
            *temp_a0_4 |= 4;
            temp_a0_5 = *((s32 *) (((s8 *) arg0) + 0));
            *((f32 *) (((s8 *) temp_a1_3) + 0x1C)) = (f32) (*((f32 *) (((s8 *) (*((void **) (((s8 *) temp_a1_3) + 4)))) + 8)));
            if ((((((((((((temp_a0_5 == 0x92) || (temp_a0_5 == 0x89000002)) || (temp_a0_5 == 0x91)) || (temp_a0_5 == 0x92)) || (temp_a0_5 == 0x93)) || (temp_a0_5 == 0x94)) || (temp_a0_5 == 0x95)) || (temp_a0_5 == 0x96)) || (temp_a0_5 == 0x97)) || (temp_a0_5 == 0x98)) || (temp_a0_5 == 0x99)) || ((var_a3 = sp14, temp_a0_5 == 0x9A))) {
            temp_v1_2 = (D_00844E88 << 5) + (((&D_840388) + 0x388) + 0x10);
            var_a3 = sp14;
            *temp_v1_2 &= 0xFFFFFBFF;
        }
            goto block_97;
        case 10:
            var_s1 = (&D_840388) + 0x388;
            var_s0 = var_s1 + 4;
            func_0026ABA0((D_00844E88 << 5) + var_s1, arg0, sp14, var_s3);
            ;
            block_43:
        var_a3 = sp14;
            temp_v0_4 = D_00844E88 << 5;
            ;
            goto block_97;
        case 11:
            var_s5 = 0;
            var_s2 = __th_get_polyvtx_buff_pt(sp14 * 0x18, (s32) var_a1);
            *((void **) (((s8 *) (((&D_840388) + 0x388) + (D_00844E88 << 5))) + 4)) = var_s2;
            if (sp14 > 0) {
            do {
                temp_a0_6 = *((s32 *) (((s8 *) var_s3) + 0x14));
                temp_a1_4 = *((s32 *) (((s8 *) var_s3) + 0x18));
                *((f32 *) (((s8 *) var_s2) + 0xC)) = (f32) (*((f32 *) (((s8 *) var_s3) + 0xC)));
                *((f32 *) (((s8 *) var_s2) + 0)) = (f32) (*((f32 *) (((s8 *) var_s3) + 0)));
                *((f32 *) (((s8 *) var_s2) + 4)) = (f32) (*((f32 *) (((s8 *) var_s3) + 4)));
                temp_a0_7 = temp_a0_6 & 0xFF;
                var_f22 = ((((f32) (((u32) (temp_a0_6 & 0xFF0000)) >> 0x10)) * 0.00392157f) * 0.5f) + ((((f32) (((u32) (temp_a1_4 & 0xFF0000)) >> 0x10)) * 0.00392157f) * 0.5f);
                temp_a1_5 = temp_a1_4 & 0xFF;
                *((f32 *) (((s8 *) var_s2) + 8)) = (f32) (*((f32 *) (((s8 *) var_s3) + 8)));
                *((f32 *) (((s8 *) var_s2) + 0x10)) = (f32) (*((f32 *) (((s8 *) var_s3) + 0x10)));
                var_f21 = ((((f32) (((u32) (temp_a0_6 & 0xFF00)) >> 8)) * 0.00392157f) * 0.5f) + ((((f32) (((u32) (temp_a1_4 & 0xFF00)) >> 8)) * 0.00392157f) * 0.5f);
                var_f4 = ((((f32) temp_a0_7) * 0.00392157f) * 0.5f) + ((((f32) temp_a1_5) * 0.00392157f) * 0.5f);
                if (var_f22 > 1.0f) {
                    var_f22 = 1.0f;
                }
                if (var_f21 > 1.0f) {
                    var_f21 = 1.0f;
                }
                if (var_f4 > 1.0f) {
                    var_f4 = 1.0f;
                }
                var_s5 += 1;
                var_s3 += 0x1C;
                temp_s1_2 = fptoui(temp_a0_7, temp_a1_5, var_f4 * 255.0f) | 0xFF000000;
                temp_s0_3 = fptoui((s32) (var_f21 * 255.0f)) << 8;
                *((s32 *) (((s8 *) var_s2) + 0x14)) = (s32) (temp_s1_2 | (temp_s0_3 | (fptoui((s32) (var_f22 * 255.0f)) << 0x10)));
                var_s2 += 0x18;
            }
            while (var_s5 < sp14);
        }
            temp_s0_4 = (&D_840388) + 0x388;
            temp_s1_3 = temp_s0_4 + 4;
            ;
            temp_a0_8 = D_00844E88 << 5;
            ;
        default:
            block_96:
        var_a3 = sp14;
            goto block_97;
        case 1:
            var_s1 = (&D_840388) + 0x388;
            var_s0 = var_s1 + 4;
            func_0026ABA0((D_00844E88 << 5) + var_s1, (void *) 0, sp14, var_s3);
            ;
            goto block_43;
        case 3:
            temp_s0_5 = (&D_840388) + 0x388;
            func_0026AEE0((D_00844E88 << 5) + temp_s0_5, arg0, sp14, var_s3);
            var_a3 = sp14;
            temp_v1_3 = (D_00844E88 << 5) + (temp_s0_5 + 0x10);
            *temp_v1_3 |= 1;
            goto block_97;
        case 8:
            temp_s2 = *((void **) (((s8 *) var_s3) + 0));
            temp_a1_6 = *((s32 *) (((s8 *) var_s3) + 8));
            temp_a0_9 = temp_a1_6 & 0xF;
            sp14 = *((s32 *) (((s8 *) temp_s2) + 0xC));
            if (temp_a0_9 != 1) {
            temp_a0_10 = D_00844E88;
            if (temp_a0_9 != 2) {
                var_a0 = (temp_a0_10 << 5) + (((&D_840388) + 0x388) + 0x10);
                var_v0_2 = (*var_a0) | 0x20;
                goto block_51;
            }
            if (!(temp_a1_6 & 0x20)) {
                var_a0 = (temp_a0_10 << 5) + (((&D_840388) + 0x388) + 0x10);
                var_v0_2 = (*var_a0) | 0x10;
                goto block_51;
            }
        } else {
            var_a0 = (D_00844E88 << 5) + (((&D_840388) + 0x388) + 0x10);
            var_v0_2 = (*var_a0) | 1;
            block_51:
            *var_a0 = var_v0_2;
        }
            if ((arg0 != ((void *) 0)) && ((*((s32 *) (((s8 *) var_s3) + 8))) < 0)) {
            temp_s0_6 = (&D_840388) + 0x388;
            var_s1_2 = __th_get_polyvtx_buff_pt(sp14 * 0x18, temp_a1_6);
            *((void **) (((s8 *) (temp_s0_6 + (D_00844E88 << 5))) + 4)) = var_s1_2;
            temp_f0 = func_0026A9A0(*((f32 *) (((s8 *) var_s3) + 4)));
            var_a2_2 = 0;
            *((f32 *) (((s8 *) (temp_s0_6 + (D_00844E88 << 5))) + 0x1C)) = temp_f0;
            if (sp14 > 0) {
                do {
                    temp_v0_5 = (var_a2_2 * 8) + (*((s32 *) (((s8 *) temp_s2) + 0)));
                    temp_v1_4 = var_a2_2 * 4;
                    temp_f0_2 = *((f32 *) (((s8 *) temp_v0_5) + 0));
                    temp_a1_7 = temp_v1_4 + (*((s32 *) (((s8 *) temp_s2) + 8)));
                    temp_v1_5 = temp_v1_4 + (*((s32 *) (((s8 *) temp_s2) + 4)));
                    var_a2_2 += 1;
                    *((f32 *) (((s8 *) var_s1_2) + 0)) = temp_f0_2;
                    *((f32 *) (((s8 *) var_s1_2) + 4)) = (f32) (*((f32 *) (((s8 *) temp_v0_5) + 4)));
                    *((f32 *) (((s8 *) var_s1_2) + 8)) = temp_f0;
                    *((f32 *) (((s8 *) var_s1_2) + 0xC)) = (f32) (*((s16 *) (((s8 *) temp_a1_7) + 0)));
                    *((f32 *) (((s8 *) var_s1_2) + 0x10)) = (f32) (*((s16 *) (((s8 *) temp_a1_7) + 2)));
                    *((s32 *) (((s8 *) var_s1_2) + 0x14)) = (s32) (*temp_v1_5);
                    var_s1_2 += 0x18;
                }
                while (var_a2_2 < sp14);
            }
            func_0026A798(arg0, *((s32 *) (((s8 *) (((&D_840388) + 0x388) + (D_00844E88 << 5))) + 4)), sp14);
            goto block_96;
        }
            var_s0_2 = __th_get_polyvtx_buff_pt(sp14 * 0x10, temp_a1_6);
            temp_f0_3 = func_0026A9A0(*((f32 *) (((s8 *) var_s3) + 4)));
            var_a3 = sp14;
            var_a2_3 = 0;
            temp_a0_11 = ((&D_840388) + 0x388) + (D_00844E88 << 5);
            *((void **) (((s8 *) temp_a0_11) + 4)) = var_s0_2;
            *((f32 *) (((s8 *) temp_a0_11) + 0x1C)) = temp_f0_3;
            if (var_a3 > 0) {
            do {
                var_a3 = sp14;
                temp_v0_6 = (var_a2_3 * 8) + (*((s32 *) (((s8 *) temp_s2) + 0)));
                temp_f0_4 = *((f32 *) (((s8 *) temp_v0_6) + 0));
                temp_v1_6 = (var_a2_3 * 4) + (*((s32 *) (((s8 *) temp_s2) + 4)));
                var_a2_3 += 1;
                *((f32 *) (((s8 *) var_s0_2) + 0)) = temp_f0_4;
                *((f32 *) (((s8 *) var_s0_2) + 8)) = temp_f0_3;
                *((f32 *) (((s8 *) var_s0_2) + 4)) = (f32) (*((f32 *) (((s8 *) temp_v0_6) + 4)));
                *((s32 *) (((s8 *) var_s0_2) + 0xC)) = (s32) (*temp_v1_6);
                var_s0_2 += 0x10;
            }
            while (var_a2_3 < var_a3);
        }
            goto block_97;
        case 12:
            func_0026AC48(var_s3, arg0, sp14, 1);
            temp_v0_7 = sp14 + 1;
            var_a3 = temp_v0_7;
            sp14 = temp_v0_7;
            goto block_97;
        case 5:
            func_0026AC48(var_s3, arg0, sp14, 0);
            goto block_96;
        case 7:
            temp_v1_7 = *((s32 *) (((s8 *) var_s3) + 8));
            temp_s2_2 = *((void **) (((s8 *) var_s3) + 0));
            if (temp_v1_7 & 2) {
            var_a0_2 = (D_00844E88 << 5) + (((&D_840388) + 0x388) + 0x10);
            var_v0_3 = (*var_a0_2) | 0x10;
            goto block_70;
        }
            if (temp_v1_7 & 1) {
            scePrintf(STR_003FDEE0, (u32) var_a1);
            loop_68:
            goto loop_68;
        }
            var_a0_2 = (D_00844E88 << 5) + (((&D_840388) + 0x388) + 0x10);
            var_v0_3 = (*var_a0_2) | 8;
            block_70:
        *var_a0_2 = var_v0_3;
            if (arg0 != ((void *) 0)) {
            var_s1_3 = 0;
            var_s0_3 = __th_get_polyvtx_buff_pt(sp14 * 0x18, (s32) var_a1);
            var_a3 = sp14;
            temp_v0_8 = ((&D_840388) + 0x388) + (D_00844E88 << 5);
            *((void **) (((s8 *) temp_v0_8) + 4)) = var_s0_3;
            *((f32 *) (((s8 *) temp_v0_8) + 0x1C)) = (f32) (*((f32 *) (((s8 *) (*((void **) (((s8 *) temp_s2_2) + 0)))) + 8)));
            if (var_a3 > 0) {
                loop_75:
                temp_f0_5 = *((s32 *) (((s8 *) temp_v0_9) + 0));
                sp0 = temp_f0_5;
                sp4 = *((s32 *) (((s8 *) temp_v0_9) + 4));
                temp_v0_9 = (var_s1_3 * 0xC) + (*((void **) (((s8 *) temp_s2_2) + 0)));
                temp_f0_6 = *((f32 *) (((s8 *) temp_v0_9) + 8));
                sp8 = temp_f0_6;
                func_00263718(0, sp, sp, var_a3);
                temp_a0_12 = var_s1_3 * 4;
                var_s1_3 += 1;
                *((s32 *) (((s8 *) var_s0_3) + 0)) = temp_f0_5;
                temp_v1_8 = temp_a0_12 + (*((s32 *) (((s8 *) temp_s2_2) + 8)));
                var_a3 = sp14;
                *((s32 *) (((s8 *) var_s0_3) + 4)) = sp4;
                *((f32 *) (((s8 *) var_s0_3) + 8)) = temp_f0_6;
                *((f32 *) (((s8 *) var_s0_3) + 0xC)) = (f32) (*((s16 *) (((s8 *) temp_v1_8) + 0)));
                *((f32 *) (((s8 *) var_s0_3) + 0x10)) = (f32) (*((s16 *) (((s8 *) temp_v1_8) + 2)));
                ;
                var_s0_3 += 0x18;
                if (var_s1_3 < var_a3) {
                    goto loop_75;
                }
            }
        } else {
            var_s1_4 = 0;
            var_s0_4 = __th_get_polyvtx_buff_pt(sp14 * 0x10, (s32) var_a1);
            var_a3 = sp14;
            temp_v0_10 = ((&D_840388) + 0x388) + (D_00844E88 << 5);
            *((f32 *) (((s8 *) temp_v0_10) + 0x1C)) = (f32) (*((f32 *) (((s8 *) (*((void **) (((s8 *) temp_s2_2) + 0)))) + 8)));
            *((void **) (((s8 *) temp_v0_10) + 4)) = var_s0_4;
            if (((s32) arg0) < var_a3) {
                loop_81:
                temp_f0_7 = *((s32 *) (((s8 *) temp_v0_11) + 0));
                temp_v0_11 = (var_s1_4 * 0xC) + (*((void **) (((s8 *) temp_s2_2) + 0)));
                sp0 = temp_f0_7;
                temp_f1 = *((s32 *) (((s8 *) temp_v0_11) + 4));
                sp4 = temp_f1;
                temp_f0_8 = *((f32 *) (((s8 *) temp_v0_11) + 8));
                sp8 = temp_f0_8;
                func_00263718(0, sp, sp, var_a3);
                temp_v1_9 = var_s1_4 * 4;
                var_s1_4 += 1;
                *((s32 *) (((s8 *) var_s0_4) + 0)) = temp_f0_7;
                var_a3 = sp14;
                *((s32 *) (((s8 *) var_s0_4) + 4)) = temp_f1;
                *((f32 *) (((s8 *) var_s0_4) + 8)) = temp_f0_8;
                ;
                var_s0_4 += 0x10;
                if (var_s1_4 < var_a3) {
                    goto loop_81;
                }
            }
        }
            goto block_97;
        case 6:
            temp_s1_4 = __th_get_polyvtx_buff_pt(0x60, (s32) var_a1);
            temp_a0_13 = *((s32 *) (((s8 *) arg0) + 0));
            temp_a2_4 = *((void **) (((s8 *) var_s3) + 0));
            if (temp_a0_13 != 0xFDE8) {
            var_a1_4 = D_00844E88;
            if (temp_a0_13 != 0x88000000) {
                var_v1 = (&D_840388) + 0x388;
                if ((temp_a0_13 != 0x89000005) && ((var_a0_3 = temp_a0_13 & 0xFFFF0000, var_v1 = (&D_840388) + 0x388, var_a0_3 != 0x89100000))) {
                    if (var_a0_3 == 0x88100000) {
                        goto block_88;
                    }
                } else {
                    goto block_90;
                }
            } else {
                goto block_89;
            }
        } else {
            block_88:
            block_89:
            var_v1 = (&D_840388) + 0x388;
            block_90:
            var_a0_3 = 0xFFFFFBFF;
            var_a1_4 = (u32) ((D_00844E88 << 5) + (var_v1 + 0x10));
            ;
        }
            temp_s0_7 = (s32 *) (((u8 *) (&D_840388)) + 0x388);
            sp0 = *((s32 *) (((s8 *) temp_a2_4) + 0));
            *((void **) (((s8 *) (temp_s0_7 + (D_00844E88 << 5))) + 4)) = temp_s1_4;
            sp4 = *((s32 *) (((s8 *) temp_a2_4) + 4));
            temp_f0_9 = func_0026A9A0((f32) var_a0_3, (s32 *) var_a1_4, temp_a2_4, *((f32 *) (((s8 *) var_s3) + 4)));
            sp10 = 0xFF;
            *((f32 *) (((s8 *) (temp_s0_7 + (D_00844E88 << 5))) + 0x1C)) = temp_f0_9;
            sp13 = 0x80;
            sp8 = temp_f0_9;
            sp12 = 0xFF;
            sp11 = 0xFF;
            if ((*((s32 *) (((s8 *) var_s3) + 8))) & 2) {
            func_00265BC8(&sp10, &sp11, &sp12, &sp13);
        }
            func_00266568(var_s3, sp, sp14, temp_s1_4);
            var_a3 = 4;
            sp14 = 4;
            goto block_97;
        case 9:
            temp_s0_8 = (&D_840388) + 0x388;
            func_0026B128((D_00844E88 << 5) + temp_s0_8, &sp14, var_s3);
            var_a3 = sp14;
            temp_v1_10 = (D_00844E88 << 5) + (temp_s0_8 + 0x10);
            *temp_v1_10 |= 0x44;
            goto block_97;
        case 13:
            temp_s0_9 = (&D_840388) + 0x388;
            *((void **) (((s8 *) (temp_s0_9 + (D_00844E88 << 5))) + 4)) = temp_v0_12;
            temp_v0_12 = __th_get_polyvtx_buff_pt(0x10, (s32) var_a1);
            ;
            var_a3 = sp14;
            temp_v1_11 = D_00844E88 << 5;
            *((f32 *) (((s8 *) temp_v0_12) + 8)) = temp_f0_10;
            temp_a0_14 = temp_v1_11 + (temp_s0_9 + 0x10);
            *((f32 *) (((s8 *) (temp_s0_9 + temp_v1_11)) + 0x1C)) = temp_f0_10;
            *temp_a0_14 |= 0x8000;
            goto block_97;
    }
}
