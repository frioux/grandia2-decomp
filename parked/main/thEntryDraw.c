/* score 61401: a compiling draft from the disc's code, not yet worked on. */
#include "common.h"

extern s32 vifUnpackBegin();

s32 vifAddMscnt();
s32 vifAddFlusha();
s32 vifUnpackBegin();
s32 vifUnpackAddQwords();
s32 vifUnpackEnd(s32);
s32 njSetBlendFromAttr(u16);
s32 thEntrySendGsState(void *, void *, s32);
s32 thTexBindFlags(s32, s32, s32, s32 *);
s32 thEntryDrawPrimitive(void *, s32);
s32 thScreenPacketSend(s32);
s32 thTexBind(s32 *, s32 *, void *, s32);
s32 scePrintf();
extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;
extern s32 njTexClamp;
extern s32 njTexFlip;
extern s32 thEntryDrawPacket;
extern s32 thPacketBuffer;
extern s32 sysHeapNodes;

void thEntryDraw(void *arg0, s32 arg1, s64 arg2, void *arg3) {
    u8 sp[0x400];
    s32 sp0;
    s32 sp4;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f14;
    f32 temp_f15;
    f32 temp_f16;
    s32 *temp_a1_4;
    s32 *temp_s6;
    s32 *var_a0_2;
    s32 *var_a1_3;
    s32 *var_a2_3;
    s32 *var_s1_4;
    s32 *var_s2;
    s32 *var_s2_2;
    s32 *var_s3;
    s32 *var_s5;
    s32 temp_a0;
    s32 temp_a1_5;
    s32 temp_a1_7;
    s32 temp_a1_9;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_t0_2;
    s32 temp_t0_3;
    s32 temp_t0_4;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 temp_v1_11;
    s32 temp_v1_13;
    s32 temp_v1_14;
    s32 temp_v1_15;
    s32 temp_v1_16;
    s32 temp_v1_17;
    s32 temp_v1_18;
    s32 temp_v1_2;
    s32 temp_v1_8;
    s32 temp_v1_9;
    s32 var_a1_5;
    s32 var_a3_2;
    s32 var_f0;
    s32 var_f0_2;
    s32 var_f0_3;
    s32 var_fp;
    s32 var_fp_2;
    s32 var_fp_3;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_v0;
    s64 temp_a1;
    s64 temp_a1_10;
    s64 temp_a1_3;
    s64 temp_a1_6;
    s64 temp_a1_8;
    s64 temp_a2_2;
    s64 temp_a2_3;
    s64 temp_a2_4;
    s64 temp_a2_5;
    s64 temp_a2_6;
    s64 temp_a2_7;
    s64 temp_a3;
    s64 temp_a3_3;
    s64 temp_a3_4;
    s64 temp_a3_5;
    s64 temp_s6_2;
    s64 var_a0_4;
    s64 var_a1_4;
    s64 var_a2;
    s64 var_v0_2;
    s64 var_v0_3;
    s64 var_v0_4;
    u32 temp_a0_2;
    u32 temp_a0_3;
    u32 temp_a0_4;
    u32 temp_a0_5;
    u32 temp_a1_2;
    u32 temp_a2;
    u32 temp_a3_2;
    u32 temp_v0_4;
    u32 temp_v1_10;
    u32 temp_v1_12;
    u32 var_a1_2;
    u32 var_a2_2;
    void *temp_s4;
    void *temp_t0;
    void *temp_t1;
    void *temp_t1_10;
    void *temp_t1_11;
    void *temp_t1_12;
    void *temp_t1_13;
    void *temp_t1_14;
    void *temp_t1_15;
    void *temp_t1_16;
    void *temp_t1_17;
    void *temp_t1_18;
    void *temp_t1_19;
    void *temp_t1_20;
    void *temp_t1_21;
    void *temp_t1_22;
    void *temp_t1_23;
    void *temp_t1_24;
    void *temp_t1_25;
    void *temp_t1_26;
    void *temp_t1_27;
    void *temp_t1_28;
    void *temp_t1_29;
    void *temp_t1_2;
    void *temp_t1_30;
    void *temp_t1_31;
    void *temp_t1_32;
    void *temp_t1_33;
    void *temp_t1_34;
    void *temp_t1_35;
    void *temp_t1_36;
    void *temp_t1_37;
    void *temp_t1_38;
    void *temp_t1_39;
    void *temp_t1_3;
    void *temp_t1_40;
    void *temp_t1_41;
    void *temp_t1_42;
    void *temp_t1_43;
    void *temp_t1_44;
    void *temp_t1_45;
    void *temp_t1_4;
    void *temp_t1_5;
    void *temp_t1_6;
    void *temp_t1_7;
    void *temp_t1_8;
    void *temp_t1_9;
    void *temp_v0_2;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;
    void *temp_v1_6;
    void *temp_v1_7;
    void *var_a0;
    void *var_a0_3;
    void *var_a1;
    void *var_a3;
    void *var_t1;
    void *var_t1_2;
    var_a2 = arg2;
    var_a3 = arg3;
    sp0 = 0;
    if (arg0 == ((void *) 0)) {
        scePrintf(STR_003FD8C0);
    } else {
        temp_v1 = *((s32 *) (((s8 *) arg0) + 0));
        if (temp_v1 & 0x1) {
            thEntryDrawPrimitive(arg0, arg1);
        } else {
            temp_a0 = *((s32 *) (((s8 *) arg0) + 0x50));
            if (temp_a0 != 0x12) {
                if (temp_v1 & 4) {
                    if (temp_a0 == 0x18) {
                        temp_t0 = *((void **) (((s8 *) arg0) + 0x54));
                        if ((*((void **) 0x8554F8)) != temp_t0) {
                            sp0 = 0;
                            *((s32 *) 0x820E40) = 0x1C;
                            var_a2_2 = 0x820000;
                            *((void **) 0x8554F8) = temp_t0;
                            var_fp = 0;
                            var_a0 = *((void **) (((s8 *) temp_t0) + 0x20));
                            temp_v0 = sp0 + 1;
                            var_a1 = *((void **) (((s8 *) temp_t0) + 0x24));
                            temp_v1_2 = temp_v0 * 0x10;
                            var_a3_2 = *((s32 *) (((s8 *) temp_t0) + 0));
                            ;
                            sp0 = temp_v0;
                            temp_t1 = temp_v1_2 + 0x820004;
                            temp_v0_2 = *((void **) (((s8 *) temp_t0) + 0x38));
                            ;
                            temp_t1_2 = temp_t1 + 4;
                            *((f32 *) (((s8 *) temp_t1) + 4)) = (f32) (*((f32 *) (((s8 *) var_a0) + 0x0)));
                            temp_t1_3 = temp_t1_2 + 4;
                            *((s32 *) (((s8 *) temp_t1_2) + 4)) = var_a3_2;
                            temp_t1_4 = temp_t1_3 + 4;
                            *((f32 *) (((s8 *) temp_t1_3) + 4)) = (f32) (*((f32 *) (((s8 *) var_a1) + 0)));
                            temp_t1_5 = temp_t1_4 + 4;
                            *((f32 *) (((s8 *) temp_t1_4) + 4)) = (f32) (*((f32 *) (((s8 *) var_a1) + 4)));
                            temp_t1_6 = temp_t1_5 + 4;
                            *((f32 *) (((s8 *) temp_t1_5) + 4)) = (f32) (*((f32 *) (((s8 *) var_a1) + 0x0)));
                            temp_t1_7 = temp_t1_6 + 4;
                            *((f32 *) (((s8 *) temp_t1_6) + 4)) = (f32) (*((f32 *) (((s8 *) temp_t0) + 0x28)));
                            temp_t1_8 = temp_t1_7 + 4;
                            *((f32 *) (((s8 *) temp_t1_7) + 4)) = (f32) (*((f32 *) (((s8 *) temp_v0_2) + 0)));
                            temp_t1_9 = temp_t1_8 + 4;
                            *((f32 *) (((s8 *) temp_t1_8) + 4)) = (f32) (*((f32 *) (((s8 *) temp_v0_2) + 4)));
                            temp_t1_10 = temp_t1_9 + 4;
                            *((f32 *) (((s8 *) temp_t1_9) + 4)) = (f32) (*((f32 *) (((s8 *) temp_v0_2) + 0x0)));
                            temp_t1_11 = temp_t1_10 + 4;
                            *((f32 *) (((s8 *) temp_t1_10) + 4)) = 1.0f;
                            temp_t1_12 = temp_t1_11 + 4;
                            *((f32 *) (((s8 *) temp_t1_11) + 4)) = (f32) (*((f32 *) (((s8 *) temp_t0) + 0x2C)));
                            temp_t1_13 = temp_t1_12 + 4;
                            *((f32 *) (((s8 *) temp_t1_12) + 4)) = (f32) (*((f32 *) (((s8 *) temp_t0) + 0x30)));
                            temp_t1_14 = temp_t1_13 + 4;
                            *((f32 *) (((s8 *) temp_t1_13) + 4)) = (f32) (*((f32 *) (((s8 *) temp_t0) + 0x34)));
                            *((f32 *) (((s8 *) temp_t1_14) + 4)) = 1.0f;
                            var_t1 = (temp_t1_14 + 4) + 4;
                            sp0 = temp_v0 + 4;
                            if ((*((s32 *) (((s8 *) temp_t0) + 0))) > 0) {
                                do {
                                    var_a1 = (void *) (var_fp * 4);
                                    var_a3_2 = sp0 + 2;
                                    var_fp += 1;
                                    var_a2_2 = sp0 + 3;
                                    ;
                                    temp_t1_15 = var_t1 + 4;
                                    ;
                                    temp_t1_16 = temp_t1_15 + 4;
                                    ;
                                    temp_t1_17 = temp_t1_16 + 4;
                                    sp0 += 1;
                                    ;
                                    *((f32 *) (((s8 *) temp_t1_16) + 4)) = (f32) (1.0f / ((*((f32 *) (((s8 *) temp_v1_3) + 4))) - (*((f32 *) (((s8 *) temp_v1_3) + 0)))));
                                    temp_t1_18 = temp_t1_17 + 4;
                                    ;
                                    temp_t1_19 = temp_t1_18 + 4;
                                    ;
                                    temp_t1_20 = temp_t1_19 + 4;
                                    ;
                                    *((f32 *) (((s8 *) temp_t1_19) + 4)) = (f32) (*((f32 *) (((s8 *) var_a0) + 0x0)));
                                    sp0 = var_a3_2;
                                    temp_t1_21 = temp_t1_20 + 4;
                                    *((f32 *) (((s8 *) temp_t1_20) + 4)) = 1.0f;
                                    temp_t1_22 = temp_t1_21 + 4;
                                    ;
                                    temp_t1_23 = temp_t1_22 + 4;
                                    ;
                                    temp_t1_24 = temp_t1_23 + 4;
                                    sp0 = var_a2_2;
                                    ;
                                    *((f32 *) (((s8 *) temp_t1_24) + 4)) = 1.0f;
                                    var_t1 = (temp_t1_24 + 4) + 4;
                                }
                                while (var_fp < (*((s32 *) (((s8 *) (*((void **) 0x8554F8))) + 0))));
                            }
                            vifUnpackBegin((u32) var_a0, (s64) var_a1, var_a2_2, (s64) var_a3_2);
                            var_a1_2 = sp0;
                            var_a0_2 = (s32 *) 0x820000;
                            goto block_30;
                        }
                    } else {
                        temp_v1_4 = *((void **) (((s8 *) arg0) + 0x54));
                        if ((*((s32 *) 0x8554F8)) != temp_v1_4) {
                            *((s32 *) 0x8554F8) = temp_v1_4;
                            sp0 = 0;
                            if (temp_a0 == 0x20) {
                                *((s32 *) 0x820E40) = 0x24;
                            } else {
                                *((s32 *) 0x820E40) = 0x24;
                            }
                            temp_v0_3 = sp0 + 1;
                            sp0 = temp_v0_3;
                            var_a0_3 = *((s32 *) 0x8554F8);
                            var_a2_3 = &thEntryDrawPacket;
                            var_a1_3 = &thEntryDrawPacket;
                            temp_t1_25 = (temp_v0_3 * 0x10) + (&thEntryDrawPacket);
                            var_fp_2 = 0;
                            *((f32 *) (((s8 *) temp_t1_25) + 0)) = (f32) (*(*((f32 **) (((s8 *) var_a0_3) + 0x20))));
                            temp_t1_26 = temp_t1_25 + 4;
                            *((f32 *) (((s8 *) temp_t1_25) + 4)) = (f32) (*((f32 *) (((s8 *) (*((f32 **) (((s8 *) (*((s32 *) 0x8554F8))) + 0x20)))) + 4)));
                            temp_t1_27 = temp_t1_26 + 4;
                            *((f32 *) (((s8 *) temp_t1_26) + 4)) = (f32) (*((f32 *) (((s8 *) (*((f32 **) (((s8 *) (*((s32 *) 0x8554F8))) + 0x20)))) + 0x0)));
                            temp_t1_28 = temp_t1_27 + 4;
                            *((s32 *) (((s8 *) temp_t1_27) + 4)) = (s32) (*((s32 *) (((s8 *) (*((s32 *) 0x8554F8))) + 0)));
                            temp_t1_29 = temp_t1_28 + 4;
                            *((f32 *) (((s8 *) temp_t1_28) + 4)) = (f32) (*(*((f32 **) (((s8 *) (*((s32 *) 0x8554F8))) + 0x24))));
                            temp_t1_30 = temp_t1_29 + 4;
                            *((f32 *) (((s8 *) temp_t1_29) + 4)) = (f32) (*((f32 *) (((s8 *) (*((f32 **) (((s8 *) (*((s32 *) 0x8554F8))) + 0x24)))) + 4)));
                            temp_t1_31 = temp_t1_30 + 4;
                            *((f32 *) (((s8 *) temp_t1_30) + 4)) = (f32) (*((f32 *) (((s8 *) (*((f32 **) (((s8 *) (*((s32 *) 0x8554F8))) + 0x24)))) + 0x0)));
                            temp_t1_32 = temp_t1_31 + 4;
                            *((f32 *) (((s8 *) temp_t1_31) + 4)) = (f32) (*((f32 *) (((s8 *) (*((s32 *) 0x8554F8))) + 0x28)));
                            temp_t1_33 = temp_t1_32 + 4;
                            *((f32 *) (((s8 *) temp_t1_32) + 4)) = (f32) (*((f32 *) (((s8 *) (*((s32 *) 0x8554F8))) + 0x2C)));
                            temp_t1_34 = temp_t1_33 + 4;
                            *((f32 *) (((s8 *) temp_t1_33) + 4)) = (f32) (*((f32 *) (((s8 *) (*((s32 *) 0x8554F8))) + 0x30)));
                            temp_t1_35 = temp_t1_34 + 4;
                            sp0 = temp_v0_3 + 3;
                            *((f32 *) (((s8 *) temp_t1_34) + 4)) = (f32) (*((f32 *) (((s8 *) (*((s32 *) 0x8554F8))) + 0x34)));
                            *((f32 *) (((s8 *) temp_t1_35) + 4)) = 1.0f;
                            var_t1_2 = (temp_t1_35 + 4) + 4;
                            if ((*((s32 *) (((s8 *) (*((s32 *) 0x8554F8))) + 0))) > 0) {
                                do {
                                    var_a1_3 = (s32 *) (var_fp_2 * 4);
                                    var_a2_3 = (s32 *) 0x850000;
                                    var_fp_2 += 1;
                                    *((f32 *) (((s8 *) var_t1_2) + 0)) = (f32) (*(*((f32 **) (((s8 *) ((*((s32 *) 0x8554F8)) + var_a1_3)) + 4))));
                                    temp_t1_36 = var_t1_2 + 4;
                                    *((f32 *) (((s8 *) var_t1_2) + 4)) = (f32) (*((f32 *) (((s8 *) (*((void **) (((s8 *) ((*((s32 *) 0x8554F8)) + var_a1_3)) + 4)))) + 4)));
                                    temp_t1_37 = temp_t1_36 + 4;
                                    *((f32 *) (((s8 *) temp_t1_36) + 4)) = (f32) (*((f32 *) (((s8 *) (*((void **) (((s8 *) ((*((s32 *) 0x8554F8)) + var_a1_3)) + 4)))) + 0x0)));
                                    temp_t1_38 = temp_t1_37 + 4;
                                    temp_v1_5 = *((void **) (((s8 *) ((*((s32 *) 0x8554F8)) + var_a1_3)) + 4));
                                    *((f32 *) (((s8 *) temp_t1_37) + 4)) = (f32) (1.0f / ((*((f32 *) (((s8 *) temp_v1_5) + 4))) - (*((f32 *) (((s8 *) temp_v1_5) + 0)))));
                                    temp_t1_39 = temp_t1_38 + 4;
                                    *((f32 *) (((s8 *) temp_t1_38) + 4)) = (f32) (*(*((f32 **) (((s8 *) (*((void **) (((s8 *) ((*((s32 *) 0x8554F8)) + var_a1_3)) + 4)))) + 0xC))));
                                    temp_t1_40 = temp_t1_39 + 4;
                                    *((f32 *) (((s8 *) temp_t1_39) + 4)) = (f32) (*((f32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) ((*((s32 *) 0x8554F8)) + var_a1_3)) + 4)))) + 0xC)))) + 4)));
                                    temp_t1_41 = temp_t1_40 + 4;
                                    *((f32 *) (((s8 *) temp_t1_40) + 4)) = (f32) (*((f32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) ((*((s32 *) 0x8554F8)) + var_a1_3)) + 4)))) + 0xC)))) + 0x0)));
                                    temp_t1_42 = temp_t1_41 + 4;
                                    *((f32 *) (((s8 *) temp_t1_41) + 4)) = 1.0f;
                                    temp_t1_43 = temp_t1_42 + 4;
                                    *((f32 *) (((s8 *) temp_t1_42) + 4)) = (f32) (*((f32 *) (((s8 *) (*((void **) (((s8 *) ((*((s32 *) 0x8554F8)) + var_a1_3)) + 4)))) + 0x10)));
                                    temp_t1_44 = temp_t1_43 + 4;
                                    var_a0_3 = sp0 + 3;
                                    *((f32 *) (((s8 *) temp_t1_43) + 4)) = (f32) (*((f32 *) (((s8 *) (*((void **) (((s8 *) ((*((s32 *) 0x8554F8)) + var_a1_3)) + 4)))) + 0x14)));
                                    temp_t1_45 = temp_t1_44 + 4;
                                    sp0 = var_a0_3;
                                    *((f32 *) (((s8 *) temp_t1_44) + 4)) = (f32) (*((f32 *) (((s8 *) (*((void **) (((s8 *) ((*((s32 *) 0x8554F8)) + var_a1_3)) + 4)))) + 0x18)));
                                    *((f32 *) (((s8 *) temp_t1_45) + 4)) = 1.0f;
                                    var_t1_2 = (temp_t1_45 + 4) + 4;
                                }
                                while (var_fp_2 < (*((s32 *) (((s8 *) (*((s32 *) 0x8554F8))) + 0))));
                            }
                            vifUnpackBegin((u32) var_a0_3, (s64) var_a1_3, (u32) var_a2_3, 0x850000);
                            var_a1_2 = (u32) sp0;
                            var_a0_2 = &thEntryDrawPacket;
                            goto block_30;
                        }
                    }
                } else
                    if ((*((s32 *) 0x8459C8)) == 0x16) {
                    temp_v1_6 = *((void **) (((s8 *) arg0) + 0x54));
                    if ((*((void **) 0x855780)) != temp_v1_6) {
                        *((void **) 0x855780) = temp_v1_6;
                        *((s64 *) 0x820E40) = 0xE;
                        var_a0_4 = *((s64 *) (((s8 *) temp_v1_6) + 0x0));
                        var_a1_4 = *((s64 *) (((s8 *) temp_v1_6) + 0x10));
                        var_a2 = *((s64 *) (((s8 *) temp_v1_6) + 0x18));
                        *((s64 *) 0x820010) = (s64) (*((s32 *) (((s8 *) temp_v1_6) + 0)));
                        *((s64 *) 0x820018) = var_a0_4;
                        *((s64 *) 0x820020) = var_a1_4;
                        *((s64 *) 0x820028) = var_a2;
                        goto block_29;
                    }
                } else {
                    temp_v1_7 = *((void **) (((s8 *) arg0) + 0x54));
                    if ((*((void **) 0x855780)) != temp_v1_7) {
                        *((void **) 0x855780) = temp_v1_7;
                        var_a3 = (void *) 0x820000;
                        *((s32 *) 0x820E40) = 0xE;
                        var_a0_4 = *((s64 *) (((s8 *) temp_v1_7) + 0x10));
                        var_a1_4 = *((s64 *) (((s8 *) temp_v1_7) + 0x18));
                        *((s32 *) 0x820010) = (s64) (*((s32 *) (((s8 *) temp_v1_7) + 0)));
                        *((s32 *) 0x820018) = (s64) (*((s64 *) (((s8 *) temp_v1_7) + 0x0)));
                        *((s32 *) 0x820020) = var_a0_4;
                        *((s32 *) 0x820028) = var_a1_4;
                        block_29:
                        vifUnpackBegin((u32) var_a0_4, var_a1_4, (u32) var_a2, (s64) var_a3);
                        var_a0_2 = (s32 *) 0x820000;
                        var_a1_2 = 3;
                        block_30:
                        vifUnpackAddQwords(var_a0_2, (s32) var_a1_2);
                        vifUnpackEnd(0x6C);
                        vifAddFlusha();
                        vifAddMscnt();
                    }
                }
            }
            if (((s32) sp0) >= 0x14) {
                scePrintf(STR_003FD8E8, (s32) sp0);
            }
            sp0 = 0;
            *((s32 *) 0x820E40) = 4;
            temp_v1_8 = (sp0 + 1) * 0x10;
            sp0 += 5;
            ;
            ;
            ;
            ;
            temp_a3 = *((s64 *) (((s8 *) arg0) + 0x24));
            temp_a1 = *((s64 *) (((s8 *) arg0) + 0x3C));
            ;
            ;
            ;
            ;
            temp_v1_9 = *((s32 *) (((s8 *) arg0) + 0x44));
            var_s0 = 1;
            if ((*((s32 *) 0x845C68)) != temp_v1_9) {
                *((s32 *) 0x845C68) = temp_v1_9;
                *((s32 *) 0x820004) = 1;
            } else {
                *((s32 *) 0x820004) = 0;
                var_s0 = 0;
            }
            vifUnpackBegin(0x820000U, temp_a1, 0x820000U, temp_a3);
            vifUnpackAddQwords(&thEntryDrawPacket, sp0, &thEntryDrawPacket);
            vifUnpackEnd(0x6C);
            if (var_s0 != 0) {
                thScreenPacketSend(*((s32 *) 0x845C68));
            }
            vifAddFlusha();
            vifAddMscnt();
            temp_s4 = *((void **) (((s8 *) arg0) + 0x68));
            if (temp_s4 != ((void *) 0)) {
                if (!((*((s32 *) (((s8 *) arg0) + 0))) & 0x40)) {
                    temp_v1_10 = *((u32 *) (((s8 *) temp_s4) + 0x1C));
                    njBlendDstMode = temp_v1_10 & 0xF;
                    njBlendSrcMode = (temp_v1_10 >> 4) & 0xF;
                } else {
                    njSetBlendFromAttr(*((u16 *) (((s8 *) arg0) + 0x4C)));
                }
                temp_v1_11 = *((s32 *) (((s8 *) temp_s4) + 0x18));
                if (((temp_v1_11 >> 2) & 1) != arg1) {
                    var_v0 = temp_v1_11 | 4;
                    if (arg1 == 0) {
                        var_v0 = temp_v1_11 & 0xFFFFFFFB;
                    }
                    *((s32 *) (((s8 *) temp_s4) + 0x18)) = var_v0;
                }
                *((s32 *) 0x820E40) = 0x14;
                *((s32 *) 0x820004) = (((s32) (*((s32 *) (((s8 *) arg0) + 0)))) >> 4) & 1;
                *((s32 *) 0x820008) = (((s32) (*((s32 *) (((s8 *) arg0) + 0)))) >> 5) & 1;
                temp_t0_2 = *((s32 *) (((s8 *) arg0) + 0x48));
                temp_v0_4 = *((u32 *) (((s8 *) temp_s4) + 0));
                temp_v1_12 = *((u32 *) (((s8 *) temp_s4) + 4));
                temp_a1_2 = *((u32 *) (((s8 *) temp_s4) + 0x0));
                temp_a2 = ((u32) (temp_v0_4 & 0xFF0000)) >> 0x10;
                temp_a3_2 = ((u32) (temp_v0_4 & 0xFF00)) >> 0x0;
                temp_a0_2 = ((u32) (temp_a1_2 & 0xFF0000)) >> 0x10;
                temp_a1_3 = temp_a1_2 & 0xFF;
                *((s32 *) 0x820038) = ((f32) temp_a1_3) * 0.00392157f;
                *((s32 *) 0x82003C) = ((f32) (temp_a1_2 >> 0x19)) * 0.0078125f;
                *((s32 *) 0x82004C) = ((f32) (temp_t0_2 >> 0x18)) * 0.01f;
                *((s32 *) 0x820010) = ((f32) temp_a2) * 0.00392157f;
                *((s32 *) 0x820014) = ((f32) temp_a3_2) * 0.00392157f;
                *((s32 *) 0x820018) = ((f32) (temp_v0_4 & 0xFF)) * 0.00392157f;
                *((s32 *) 0x82001C) = ((f32) (temp_v0_4 >> 0x19)) * 0.0078125f;
                *((s32 *) 0x820020) = ((f32) (((u32) (temp_v1_12 & 0xFF0000)) >> 0x10)) * 0.00392157f;
                temp_f15 = ((f32) temp_a0_2) * 0.00392157f;
                *((s32 *) 0x820024) = ((f32) (((u32) (temp_v1_12 & 0xFF00)) >> 0x0)) * 0.00392157f;
                temp_f16 = ((f32) (((u32) (temp_a1_2 & 0xFF00)) >> 0x0)) * 0.00392157f;
                *((s32 *) 0x820028) = ((f32) (temp_v1_12 & 0xFF)) * 0.00392157f;
                temp_f12 = ((f32) (((s32) ((temp_t0_2 & 0xFF0000) << 0x0)) >> 0x18)) * 0.01f;
                *((s32 *) 0x82002C) = ((f32) (temp_v1_12 >> 0x19)) * 0.0078125f;
                temp_f13 = ((f32) (((s32) (temp_t0_2 << 0x10)) >> 0x18)) * 0.01f;
                *((s32 *) 0x820030) = temp_f15;
                temp_f14 = ((f32) ((s8) temp_t0_2)) * 0.01f;
                *((s32 *) 0x820034) = temp_f16;
                *((s32 *) 0x820040) = temp_f12;
                *((s32 *) 0x820044) = temp_f13;
                *((s32 *) 0x820048) = temp_f14;
                vifUnpackBegin(temp_a0_2, temp_a1_3, temp_a2, (s64) temp_a3_2, temp_f12, temp_f13, temp_f14, temp_f15, temp_f16, 0x3C23D70A, 0x3C000000);
                vifUnpackAddQwords((s32 *) 0x820000, 5);
                vifUnpackEnd(0x6C);
                vifAddFlusha();
                vifAddMscnt();
                temp_t0_3 = *((s32 *) (((s8 *) temp_s4) + 0x18));
                if (temp_t0_3 & 2) {
                    temp_a1_4 = *((s32 **) (((s8 *) temp_s4) + 0x10));
                    if (temp_a1_4 != ((s32 *) 0xFFFFFFFE)) {
                        if (temp_a1_4 != (*((s32 **) 0x8459D4))) {
                            sp0 = 0;
                            *((s32 **) 0x8459D4) = temp_a1_4;
                            njTexClamp = (s32) (*((u8 *) (((s8 *) temp_s4) + 0x16)));
                            njTexFlip = (s32) (*((u8 *) (((s8 *) temp_s4) + 0x17)));
                            thTexBindFlags(temp_t0_3 & 4, ((u32) ((*temp_a1_4) + 0xFFFDD7EC)) > 1U, 0, &njTexFlip);
                            thTexBind(*((s32 **) 0x8459D4), &thPacketBuffer, sp, 0);
                        }
                    }
                }
                var_fp_3 = 0;
                thEntrySendGsState(arg0, temp_s4, arg1);
                temp_t0_4 = *((s32 *) (((s8 *) temp_s4) + 0xC));
                sp4 = temp_t0_4;
                var_s5 = *(((*((s32 *) (((s8 *) temp_s4) + 0x24))) * 0x10) + (&sysHeapNodes));
                if (temp_t0_4 > 0) {
                    loop_56:
                    var_s3 = var_s5 + 0x10;
                    if ((*((s32 *) (((s8 *) var_s5) + 0x0))) == 0x56545848) {
                        temp_v1_13 = *((s32 *) (((s8 *) temp_s4) + 0x20));
                        switch (temp_v1_13) {
                            case 0xC:
                                temp_v1_14 = *((s32 *) (((s8 *) arg0) + 0x50));
                                var_s2 = var_s3;
                                var_s1 = *((s32 *) (((s8 *) var_s5) + 0));
                                if (((temp_v1_14 == 0x18) || (temp_v1_14 == 0x20)) || ((var_a1_5 = 0, temp_v1_14 == 0x22))) {
                                var_a1_5 = 1;
                            }
                                *((s32 *) 0x820E40) = 0xC;
                                var_f0 = 0x3F800000;
                                *((s32 *) 0x820004) = *((s32 *) (((s8 *) arg0) + 0x50));
                                if ((*((s32 *) (((s8 *) var_s5) + 4))) & 2) {
                                var_f0 = 0xBF800000;
                            }
                                *((s32 *) 0x820008) = var_f0;
                                *((s32 *) 0x82000C) = (((s32) (*((s32 *) (((s8 *) temp_s4) + 0x18)))) >> 3) & 1;
                                *((s32 *) 0x820010) = (((s32) (*((s32 *) (((s8 *) arg0) + 0)))) >> 4) & 1;
                                *((s32 *) 0x820018) = var_a1_5;
                                *((s32 *) 0x820028) = 0x412;
                                *((s32 *) 0x820014) = (f32) ((((s32) (*((s32 *) (((s8 *) arg0) + 0)))) >> 5) & 1);
                                if (var_s1 > 0) {
                                do {
                                    temp_a1_5 = *((s32 *) (((s8 *) temp_s4) + 0x18));
                                    temp_v1_15 = (*((s32 *) (((s8 *) temp_s4) + 0x28))) & 7;
                                    temp_s0 = (var_s1 < 0x46) ? (var_s1) : (0x46);
                                    temp_a2_2 = (!(temp_a1_5 & 2)) ? (temp_v1_15 | 0x0) : (temp_v1_15 | 0x18);
                                    temp_a1_6 = temp_a1_5 & 4;
                                    temp_a2_3 = (temp_a1_6 != 0) ? (temp_a2_2 | 0x40) : (temp_a2_2);
                                    temp_a0_3 = (*((s32 *) (((s8 *) arg0) + 0))) & 2;
                                    temp_a3_3 = (temp_s0 | 0x8000) | (0x8000 << 0x1F);
                                    if (temp_a0_3 != 0) {
                                        var_v0_2 = (temp_a2_3 | 0x20) << 0x2F;
                                    } else {
                                        var_v0_2 = temp_a2_3 << 0x2F;
                                    }
                                    *((s64 *) (((s8 *) (&thEntryDrawPacket)) + 0x20)) = (s64) ((temp_a3_3 | var_v0_2) | (0xC000 << 0x2E));
                                    vifUnpackBegin(temp_a0_3, temp_a1_6, (u32) temp_a2_3, temp_a3_3);
                                    vifUnpackAddQwords(&thEntryDrawPacket, 3);
                                    vifUnpackAddQwords(var_s2, temp_s0 * 3);
                                    vifUnpackEnd(0x6C);
                                    vifAddFlusha();
                                    vifAddMscnt();
                                    temp_s1 = (var_s1 + 3) - temp_s0;
                                    var_s1 = (temp_s1 <= 3) ? (0) : (temp_s1);
                                    var_s2 += (temp_s0 * 0x30) - 0x90;
                                }
                                while (var_s1 > 0);
                            }
                                block_81:
                            var_s3 += (*((s32 *) (((s8 *) var_s5) + 0))) * 0x30;
                                break;
                            case 0xA:
                            case 0x0:
                                var_s1_2 = *((s32 *) (((s8 *) var_s5) + 0));
                                *((s32 *) 0x820E40) = temp_v1_13;
                                var_f0_2 = 0x3F800000;
                                *((s32 *) 0x820004) = (s32) (*((s32 *) (((s8 *) arg0) + 0x50)));
                                var_s2_2 = var_s3;
                                if ((*((s32 *) (((s8 *) var_s5) + 4))) & 2) {
                                var_f0_2 = 0xBF800000;
                            }
                                *((s32 *) 0x820008) = var_f0_2;
                                *((s32 *) 0x820018) = 0x412;
                                *((s32 *) 0x82000C) = (s32) ((((s32) (*((s32 *) (((s8 *) temp_s4) + 0x18)))) >> 3) & 1);
                                if (var_s1_2 > 0) {
                                do {
                                    temp_a1_7 = *((s32 *) (((s8 *) temp_s4) + 0x18));
                                    temp_v1_16 = (*((s32 *) (((s8 *) temp_s4) + 0x28))) & 7;
                                    temp_s0_2 = (var_s1_2 < 0x46) ? (var_s1_2) : (0x46);
                                    temp_a2_4 = (!(temp_a1_7 & 2)) ? (temp_v1_16 | 0x0) : (temp_v1_16 | 0x18);
                                    temp_a1_8 = temp_a1_7 & 4;
                                    temp_a2_5 = (temp_a1_8 != 0) ? (temp_a2_4 | 0x40) : (temp_a2_4);
                                    temp_a0_4 = (*((s32 *) (((s8 *) arg0) + 0))) & 2;
                                    temp_a3_4 = (temp_s0_2 | 0x8000) | (0x8000 << 0x1F);
                                    if (temp_a0_4 != 0) {
                                        var_v0_3 = (temp_a2_5 | 0x20) << 0x2F;
                                    } else {
                                        var_v0_3 = temp_a2_5 << 0x2F;
                                    }
                                    *((s64 *) (((s8 *) (&thEntryDrawPacket)) + 0x10)) = (s64) ((temp_a3_4 | var_v0_3) | (0xC000 << 0x2E));
                                    vifUnpackBegin(temp_a0_4, temp_a1_8, (u32) temp_a2_5, temp_a3_4);
                                    vifUnpackAddQwords(&thEntryDrawPacket, 2);
                                    vifUnpackAddQwords(var_s2_2, temp_s0_2 * 3);
                                    vifUnpackEnd(0x6C);
                                    vifAddFlusha();
                                    vifAddMscnt();
                                    temp_s1_2 = (var_s1_2 + 3) - temp_s0_2;
                                    var_s1_2 = (temp_s1_2 <= 3) ? (0) : (temp_s1_2);
                                    var_s2_2 += (temp_s0_2 * 0x30) - 0x90;
                                }
                                while (var_s1_2 > 0);
                            }
                                goto block_81;
                            case 0x6:
                            case 0x26:
                                var_s1_3 = *((s32 *) (((s8 *) var_s5) + 0));
                                *((s32 *) 0x820E40) = temp_v1_13;
                                var_f0_3 = 0x3F800000;
                                *((s32 *) 0x820004) = (s32) (*((s32 *) (((s8 *) arg0) + 0x50)));
                                temp_s6 = var_s3;
                                if ((*((s32 *) (((s8 *) var_s5) + 4))) & 2) {
                                var_f0_3 = 0xBF800000;
                            }
                                *((s32 *) 0x820008) = var_f0_3;
                                *((s32 *) 0x820018) = 0x412;
                                *((s32 *) 0x82000C) = (s32) ((((s32) (*((s32 *) (((s8 *) temp_s4) + 0x18)))) >> 3) & 1);
                                if (var_s1_3 > 0) {
                                do {
                                    temp_a1_9 = *((s32 *) (((s8 *) temp_s4) + 0x18));
                                    temp_v1_17 = (*((s32 *) (((s8 *) temp_s4) + 0x28))) & 7;
                                    temp_s0_3 = (var_s1_3 < 0x46) ? (var_s1_3) : (0x46);
                                    temp_a2_6 = (!(temp_a1_9 & 2)) ? (temp_v1_17 | 0x0) : (temp_v1_17 | 0x18);
                                    temp_a1_10 = temp_a1_9 & 4;
                                    temp_a2_7 = (temp_a1_10 != 0) ? (temp_a2_6 | 0x40) : (temp_a2_6);
                                    temp_a0_5 = (*((s32 *) (((s8 *) arg0) + 0))) & 2;
                                    temp_a3_5 = (temp_s0_3 | 0x8000) | (0x8000 << 0x1F);
                                    if (temp_a0_5 != 0) {
                                        var_v0_4 = (temp_a2_7 | 0x20) << 0x2F;
                                    } else {
                                        var_v0_4 = temp_a2_7 << 0x2F;
                                    }
                                    *((s64 *) (((s8 *) (&thEntryDrawPacket)) + 0x10)) = (s64) ((temp_a3_5 | var_v0_4) | (0xC000 << 0x2E));
                                    vifUnpackBegin(temp_a0_5, temp_a1_10, (u32) temp_a2_7, temp_a3_5);
                                    vifUnpackAddQwords(&thEntryDrawPacket, 2);
                                    vifUnpackAddQwords(var_s3, temp_s0_3 * 2);
                                    vifUnpackEnd(0x6C);
                                    vifAddFlusha();
                                    vifAddMscnt();
                                    temp_s1_3 = (var_s1_3 + 3) - temp_s0_3;
                                    var_s1_3 = (temp_s1_3 <= 3) ? (0) : (temp_s1_3);
                                    var_s3 += (temp_s0_3 - 3) << 5;
                                }
                                while (var_s1_3 > 0);
                            }
                                var_s3 = temp_s6 + ((*((s32 *) (((s8 *) var_s5) + 0))) << 5);
                                break;
                            case 0x1000:
                                temp_v1_18 = *((s32 *) (((s8 *) var_s5) + 0));
                                *((s32 *) 0x820E40) = 0x0;
                                var_s1_4 = var_s3;
                                *((s32 *) 0x820004) = 0x12;
                                *((s32 *) 0x820008) = 0x3F800000;
                                *((s32 *) 0x82000C) = 0;
                                *((s32 *) 0x820018) = 0x412;
                                if (temp_v1_18 > 0) {
                                var_s0_2 = temp_v1_18;
                                temp_s6_2 = (0x3025C000 << 0x20) | 0x8003;
                                *((s64 *) (((s8 *) (&thEntryDrawPacket)) + 0x10)) = temp_s6_2;
                                loop_96:
                                var_s0_2 -= 1;
                                vifUnpackBegin();
                                vifUnpackAddQwords(&thEntryDrawPacket, 2);
                                vifUnpackAddQwords(var_s1_4, 9);
                                var_s1_4 += 0x90;
                                vifUnpackEnd(0x6C);
                                vifAddFlusha();
                                vifAddMscnt();
                                if (var_s0_2 != 0) {
                                    *((s64 *) (((s8 *) (&thEntryDrawPacket)) + 0x10)) = temp_s6_2;
                                    goto loop_96;
                                }
                            }
                                var_s3 += (*((s32 *) (((s8 *) var_s5) + 0))) * 0x90;
                                break;
                        }
                        if (!((*((s32 *) (((s8 *) var_s5) + 4))) & 1)) {
                            var_fp_3 += 1;
                            var_s5 = var_s3;
                            if (var_fp_3 < sp4) {
                                goto loop_56;
                            }
                        }
                    }
                }
            }
        }
    }
}
