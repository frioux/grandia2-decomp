/* score 20641: a compiling draft from the disc's code, not yet worked on. */
#include "common.h"
/* G: 8 */

s32 thMotionGetKeys(s32, s32 **, s32 **);
s32 scePrintf(s32 *, s32, s32);
extern void *njCnkMotion;
extern f32 njCnkMotionFrame;

s32 thMotionGetValue(s32 arg0, f32 *arg1) {
    s32 sp0;
    u8 sp[0x400];
    s32 *sp4;
    s32 *sp8;
    s32 *spC;
    s32 *sp10;
    s32 *sp14;
    s32 *sp18;
    s32 *sp1C;
    f32 *var_a1;
    f32 *var_a1_2;
    f32 *var_a1_3;
    f32 *var_a1_4;
    f32 temp_f0_4;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f6;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 var_f1_6;
    f32 var_f1_7;
    f32 var_f1_8;
    f32 var_f1_9;
    f32 var_f2;
    s32 *var_v0_2;
    s32 *var_v0_3;
    s32 *var_v0_4;
    s32 *var_v0_5;
    s32 *var_v1;
    s32 *var_v1_2;
    s32 *var_v1_3;
    s32 temp_f0;
    s32 temp_f0_2;
    s32 temp_f0_3;
    s32 temp_f1;
    s32 temp_f1_2;
    s32 temp_f1_3;
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_11;
    s32 temp_v0_12;
    s32 temp_v0_13;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;
    s32 var_v0;
    if (njCnkMotion != ((void *) 0)) {
        temp_v0 = *((s32 *) (((s8 *) njCnkMotion) + 4));
        if (temp_v0 >= 0) {
            var_f1 = (f32) temp_v0;
        } else {
            var_f1 = 2.0f * ((f32) ((temp_v0 & 1) | (((u32) temp_v0) >> 1)));
        }
        var_v0 = 0;
        if (!(var_f1 <= njCnkMotionFrame)) {
            if (arg0 & 0x4D) {
                if (thMotionGetKeys(arg0, sp, &sp4) != 0) {
                    ;
                    if (temp_v0_2 >= 0) {
                        var_f1_2 = (f32) temp_v0_2;
                    } else {
                        var_f1_2 = 2.0f * ((f32) ((temp_v0_2 & 1) | (((u32) temp_v0_2) >> 1)));
                    }
                    temp_v0_3 = *sp4;
                    if (temp_v0_3 >= 0) {
                        var_f1_3 = (f32) temp_v0_3;
                    } else {
                        var_f1_3 = 2.0f * ((f32) ((temp_v0_3 & 1) | (((u32) temp_v0_3) >> 1)));
                    }
                    ;
                    if (temp_v0_4 >= 0) {
                        var_f0 = (f32) temp_v0_4;
                    } else {
                        var_f0 = 2.0f * ((f32) ((temp_v0_4 & 1) | (((u32) temp_v0_4) >> 1)));
                    }
                    var_v0_2 = sp0 + 4;
                    var_a1 = arg1;
                    var_v1 = (s32 *) (((u8 *) sp4) + 4);
                    var_a0 = 2;
                    temp_f2 = (njCnkMotionFrame - var_f1_2) / (var_f1_3 - var_f0);
                    do {
                        temp_f1 = *var_v0_2;
                        var_a0 -= 1;
                        temp_f0 = *var_v1;
                        var_v0_2 += 0x1;
                        var_v1 += 0x1;
                        *var_a1 = ((1.0f - temp_f2) * ((f32) temp_f1)) + (temp_f2 * ((f32) temp_f0));
                        var_a1 += 0x1;
                    }
                    while (var_a0 >= 0);
                    goto block_65;
                }
                goto block_63;
            }
            if (arg0 & 0x2000) {
                if (thMotionGetKeys(arg0, &sp8, &spC) != 0) {
                    temp_v0_5 = *((s32 *) (((s8 *) sp8) + 0));
                    if (temp_v0_5 >= 0) {
                        var_f1_4 = (f32) temp_v0_5;
                    } else {
                        var_f1_4 = 2.0f * ((f32) ((temp_v0_5 & 1) | (((u32) temp_v0_5) >> 1)));
                    }
                    temp_v0_6 = *((s32 *) (((s8 *) spC) + 0));
                    if (temp_v0_6 >= 0) {
                        var_f1_5 = (f32) temp_v0_6;
                    } else {
                        var_f1_5 = 2.0f * ((f32) ((temp_v0_6 & 1) | (((u32) temp_v0_6) >> 1)));
                    }
                    temp_v0_7 = *((s32 *) (((s8 *) sp8) + 0));
                    if (temp_v0_7 >= 0) {
                        var_f2 = (f32) temp_v0_7;
                    } else {
                        var_f2 = 2.0f * ((f32) ((temp_v0_7 & 1) | (((u32) temp_v0_7) >> 1)));
                    }
                    temp_f6 = (njCnkMotionFrame - var_f1_4) / (var_f1_5 - var_f2);
                    var_v1_2 = (s32 *) (((u8 *) spC) + 4);
                    if ((((((*((f32 *) (((s8 *) sp8) + 4))) * (*((f32 *) (((s8 *) spC) + 4)))) + ((*((f32 *) (((s8 *) sp8) + 8))) * (*((f32 *) (((s8 *) spC) + 8))))) + ((*((f32 *) (((s8 *) sp8) + 0xC))) * (*((f32 *) (((s8 *) spC) + 0xC))))) + ((*((f32 *) (((s8 *) sp8) + 0x10))) * (*((f32 *) (((s8 *) spC) + 0x10))))) >= 0.0f) {
                        var_a1_2 = arg1;
                        var_v0_3 = (s32 *) (((u8 *) sp8) + 4);
                        var_a0_2 = 3;
                        do {
                            temp_f1_2 = *var_v0_3;
                            var_a0_2 -= 1;
                            temp_f0_2 = *var_v1_2;
                            var_v0_3 += 0x1;
                            var_v1_2 += 0x1;
                            *var_a1_2 = ((1.0f - temp_f6) * ((f32) temp_f1_2)) + (temp_f6 * ((f32) temp_f0_2));
                            var_a1_2 += 0x1;
                        }
                        while (var_a0_2 >= 0);
                    } else {
                        var_a1_3 = arg1;
                        var_v0_4 = (s32 *) (((u8 *) sp8) + 4);
                        var_a0_3 = 3;
                        do {
                            temp_f1_3 = *var_v0_4;
                            var_a0_3 -= 1;
                            temp_f0_3 = *var_v1_2;
                            var_v0_4 += 0x1;
                            var_v1_2 += 0x1;
                            *var_a1_3 = ((1.0f - temp_f6) * ((f32) temp_f1_3)) - (temp_f6 * ((f32) temp_f0_3));
                            var_a1_3 += 0x1;
                        }
                        while (var_a0_3 >= 0);
                    }
                    goto block_65;
                }
                goto block_63;
            }
            if (arg0 & 2) {
                if (thMotionGetKeys(arg0, &sp10, &sp14) != 0) {
                    temp_v0_8 = *sp10;
                    if (temp_v0_8 >= 0) {
                        var_f1_6 = (f32) temp_v0_8;
                    } else {
                        var_f1_6 = 2.0f * ((f32) ((temp_v0_8 & 1) | (((u32) temp_v0_8) >> 1)));
                    }
                    temp_v0_9 = *sp14;
                    if (temp_v0_9 >= 0) {
                        var_f1_7 = (f32) temp_v0_9;
                    } else {
                        var_f1_7 = 2.0f * ((f32) ((temp_v0_9 & 1) | (((u32) temp_v0_9) >> 1)));
                    }
                    temp_v0_10 = *sp10;
                    if (temp_v0_10 >= 0) {
                        var_f0_2 = (f32) temp_v0_10;
                    } else {
                        var_f0_2 = 2.0f * ((f32) ((temp_v0_10 & 1) | (((u32) temp_v0_10) >> 1)));
                    }
                    var_v0_5 = (s32 *) (((u8 *) sp10) + 4);
                    var_a1_4 = arg1;
                    var_v1_3 = (s32 *) (((u8 *) sp14) + 4);
                    var_a0_4 = 2;
                    temp_f2_2 = (njCnkMotionFrame - var_f1_6) / (var_f1_7 - var_f0_2);
                    do {
                        temp_f1_4 = (f32) (*var_v0_5);
                        var_a0_4 -= 1;
                        temp_f0_4 = (f32) (*var_v1_3);
                        var_v0_5 += 0x1;
                        var_v1_3 += 0x1;
                        *var_a1_4 = (s32) (((1.0f - temp_f2_2) * temp_f1_4) + (temp_f2_2 * temp_f0_4));
                        var_a1_4 += 0x1;
                    }
                    while (var_a0_4 >= 0);
                    goto block_65;
                }
                goto block_63;
            }
            if (arg0 & 0x180) {
                if (thMotionGetKeys(arg0, &sp18, &sp1C) != 0) {
                    temp_v0_11 = *((s32 *) (((s8 *) sp18) + 0));
                    if (temp_v0_11 >= 0) {
                        var_f1_8 = (f32) temp_v0_11;
                    } else {
                        var_f1_8 = 2.0f * ((f32) ((temp_v0_11 & 1) | (((u32) temp_v0_11) >> 1)));
                    }
                    temp_v0_12 = *((s32 *) (((s8 *) sp1C) + 0));
                    if (temp_v0_12 >= 0) {
                        var_f0_3 = (f32) temp_v0_12;
                    } else {
                        var_f0_3 = 2.0f * ((f32) ((temp_v0_12 & 1) | (((u32) temp_v0_12) >> 1)));
                    }
                    temp_v0_13 = *((s32 *) (((s8 *) sp18) + 0));
                    if (temp_v0_13 >= 0) {
                        var_f1_9 = (f32) temp_v0_13;
                    } else {
                        var_f1_9 = 2.0f * ((f32) ((temp_v0_13 & 1) | (((u32) temp_v0_13) >> 1)));
                    }
                    temp_f1_5 = (njCnkMotionFrame - var_f1_8) / (var_f0_3 - var_f1_9);
                    *arg1 = (s32) (((1.0f - temp_f1_5) * ((f32) (*((s32 *) (((s8 *) sp18) + 4))))) + (temp_f1_5 * ((f32) (*((s32 *) (((s8 *) sp1C) + 4))))));
                    goto block_65;
                }
                goto block_63;
            }
            scePrintf(STR_003FDCF8, arg0, arg0);
            block_65:
            var_v0 = 1;
            return var_v0;
        }
        return var_v0;
    }
    block_63:
    return 0;
}
