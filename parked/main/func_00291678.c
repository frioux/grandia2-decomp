/* score 11097: a compiling draft from the disc's code, not yet worked on. */
#include "common.h"

s32 dbgWindowPrint();
extern u8 *D_0040194C;
extern u8 D_00401950;
extern u8 dbgTextCursorMark;

void dbgWidgetDraw(void *arg0) {
    u8 sp[0x400];
    u8 sp100;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f0_5;
    f32 var_f0_6;
    f32 var_f0_7;
    f32 var_f0_8;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 temp_a2_3;
    s32 temp_a3;
    s32 temp_a3_3;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s3;
    s32 temp_s3_2;
    s32 temp_s4;
    s32 temp_s4_2;
    s32 temp_v0;
    s32 temp_v1_2;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a2;
    s32 var_s2_4;
    s8 *temp_v1_3;
    u32 temp_s0;
    u32 temp_s2;
    u32 temp_s2_2;
    u32 temp_t0;
    u32 var_a0;
    u32 var_s2;
    u32 var_s2_2;
    u32 var_s2_3;
    u32 var_v1;
    u8 *temp_a0_5;
    u8 *temp_a3_2;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v1;
    u8 temp_s0_2;
    temp_s0 = *((u32 *) (((s8 *) arg0) + 0x10));
    temp_a0 = *((s32 *) (((s8 *) arg0) + 0x20));
    temp_s3 = *((s32 *) (((s8 *) arg0) + 8));
    temp_s4 = *((s32 *) (((s8 *) arg0) + 0xC));
    if (!(temp_a0 & 0x100)) {
        temp_a1 = *((s32 *) (((s8 *) arg0) + 0));
        if (temp_a1 == 5) {
            if (temp_a0 & 0x10) {
                D_00401950 = 0x2D;
                var_s2 = 0;
                if ((*((u32 *) (((s8 *) arg0) + 0x14))) != 0) {
                    do {
                        temp_a2 = temp_s4 + var_s2;
                        var_s2 += 1;
                        dbgWindowPrint(*((s32 *) (((s8 *) arg0) + 4)), temp_s3, temp_a2, sp);
                    }
                    while (var_s2 < ((u32) (*((u32 *) (((s8 *) arg0) + 0x14)))));
                }
                temp_a3 = (*((u32 *) (((s8 *) arg0) + 0x14))) - 1;
                if ((*((s32 *) (((s8 *) arg0) + 0x28))) != 0) {
                    temp_a0_2 = *((s32 *) (((s8 *) arg0) + 0x34));
                    temp_f2 = ((f32) ((*((s32 *) (((s8 *) arg0) + 0x3C))) - temp_a0_2)) / ((f32) ((*((s32 *) (((s8 *) arg0) + 0x38))) - temp_a0_2));
                    if (temp_a3 >= 0) {
                        var_f0 = (f32) temp_a3;
                    } else {
                        var_f0 = 2.0f * ((f32) ((temp_a3 & 1) | (((u32) temp_a3) >> 1)));
                    }
                    temp_v0 = (*((u32 *) (((s8 *) arg0) + 0x14))) - 1;
                    if ((temp_f2 * var_f0) >= 0.0f) {
                        if (temp_v0 >= 0) {
                            var_f0_2 = (f32) temp_v0;
                        } else {
                            var_f0_2 = 2.0f * ((f32) ((temp_v0 & 1) | (((u32) temp_v0) >> 1)));
                        }
                        var_f0_3 = (temp_f2 * var_f0_2) + 0.5f;
                    } else {
                        if (temp_v0 >= 0) {
                            var_f0_4 = (f32) temp_v0;
                        } else {
                            var_f0_4 = 2.0f * ((f32) ((temp_v0 & 1) | (((u32) temp_v0) >> 1)));
                        }
                        var_f0_3 = (temp_f2 * var_f0_4) - 0.5f;
                    }
                    var_a2 = temp_s4 + ((s32) var_f0_3);
                    if ((*((s32 *) (((s8 *) arg0) + 0x20))) & 2) {
                        var_a1 = temp_s3;
                        goto block_20;
                    }
                    var_a1 = temp_s3;
                    goto block_22;
                }
            } else {
                var_s2_2 = 0;
                if (temp_s0 != 0) {
                    do {
                        temp_v1 = &sp[var_s2_2];
                        var_s2_2 += 1;
                        *temp_v1 = 0x3D;
                    }
                    while (var_s2_2 < temp_s0);
                }
                sp[var_s2_2] = 0;
                dbgWindowPrint(*((s32 *) (((s8 *) arg0) + 4)), temp_s3, temp_s4, sp);
                if ((*((s32 *) (((s8 *) arg0) + 0x28))) != 0) {
                    temp_a0_3 = *((s32 *) (((s8 *) arg0) + 0x34));
                    temp_f2_2 = ((f32) ((*((s32 *) (((s8 *) arg0) + 0x3C))) - temp_a0_3)) / ((f32) ((*((s32 *) (((s8 *) arg0) + 0x38))) - temp_a0_3));
                    if ((temp_s0 - 1) >= 0) {
                        var_f0_5 = (f32) (temp_s0 - 1);
                    } else {
                        var_f0_5 = 2.0f * ((f32) (((temp_s0 - 1) & 1) | (((u32) (temp_s0 - 1)) >> 1)));
                    }
                    if ((temp_f2_2 * var_f0_5) >= 0.0f) {
                        if ((temp_s0 - 1) >= 0) {
                            var_f0_6 = (f32) (temp_s0 - 1);
                        } else {
                            var_f0_6 = 2.0f * ((f32) (((temp_s0 - 1) & 1) | (((u32) (temp_s0 - 1)) >> 1)));
                        }
                        var_f0_7 = (temp_f2_2 * var_f0_6) + 0.5f;
                    } else {
                        if ((temp_s0 - 1) >= 0) {
                            var_f0_8 = (f32) (temp_s0 - 1);
                        } else {
                            var_f0_8 = 2.0f * ((f32) (((temp_s0 - 1) & 1) | (((u32) (temp_s0 - 1)) >> 1)));
                        }
                        var_f0_7 = (temp_f2_2 * var_f0_8) - 0.5f;
                    }
                    var_a1 = temp_s3 + ((s32) var_f0_7);
                    if ((*((s32 *) (((s8 *) arg0) + 0x20))) & 2) {
                        var_a2 = temp_s4;
                        block_20:
                        dbgWindowPrint(*((s32 *) (((s8 *) arg0) + 4)), var_a1, var_a2, &D_00401950, var_s2);
                    } else {
                        var_a2 = temp_s4;
                        block_22:
                        dbgWindowPrint(*((s32 *) (((s8 *) arg0) + 4)), var_a1, var_a2, &D_00401950);
                    }
                }
            }
        } else
            if (temp_a1 == 1) {
            temp_v0_2 = *(*((u8 ***) (((s8 *) arg0) + 0x30)));
            if (temp_v0_2 != ((void *) 0)) {
                *((u8 **) (((s8 *) arg0) + 0x18)) = temp_v0_2;
            }
        }
        switch (*((s32 *) (((s8 *) arg0) + 0))) {
            case 3:
                temp_s4_2 = (*((s32 *) (((s8 *) arg0) + 0xC))) + (((u32) (*((u32 *) (((s8 *) arg0) + 0x14)))) >> 1);
                temp_s3_2 = *((s32 *) (((s8 *) arg0) + 8));
                var_a1_2 = *((s32 *) (((s8 *) arg0) + 0x34));
                temp_a2_3 = *((s32 *) (((s8 *) arg0) + 0x3C));
                temp_t0 = *((u32 *) (((s8 *) arg0) + 0x10));
                temp_s2 = ((s32 (*)()) strlen)(*((u8 **) (((s8 *) arg0) + 0x18)), *((s32 *) (((s8 *) arg0) + 0))) - var_a1_2;
                if (((u32) (temp_a2_3 - var_a1_2)) >= temp_t0) {
                temp_a0_4 = *((s32 *) (((s8 *) arg0) + 0x38));
                if (temp_a0_4 >= temp_a2_3) {
                    var_v1 = temp_t0 - 1;
                    if (var_a1_2 != temp_a2_3) {
                        loop_54:
                        temp_v1_2 = var_a1_2 + 1;
                        *((s32 *) (((s8 *) arg0) + 0x34)) = temp_v1_2;
                        if ((((u32) (temp_a2_3 - temp_v1_2)) >= temp_t0) && (temp_a0_4 >= temp_a2_3)) {
                            var_a1_2 = temp_v1_2;
                            if (temp_v1_2 == temp_a2_3) {
                            } else {
                                goto loop_54;
                            }
                        }
                        goto block_59;
                    }
                } else {
                    goto block_59;
                }
            } else {
                block_59:
                var_v1 = temp_t0 - 1;
            }
                temp_s2_2 = (temp_s2 >= temp_t0) ? (var_v1) : (temp_s2);
                var_a0 = 0;
                if (temp_t0 != 0) {
                do {
                    temp_v1_3 = (&sp100) + var_a0;
                    var_a0 += 1;
                    *temp_v1_3 = 0x20;
                }
                while (var_a0 < temp_t0);
            }
                *((&sp100) + var_a0) = 0;
                dbgWindowPrint(*((s32 *) (((s8 *) arg0) + 4)), temp_s3_2, temp_s4_2, &sp100);
                if (((*((s32 *) (((s8 *) arg0) + 0x28))) != 0) && ((*((s32 *) (((s8 *) arg0) + 0x20))) & 0x20)) {
                dbgWindowPrint(*((s32 *) (((s8 *) arg0) + 4)), (temp_s3_2 + (*((s32 *) (((s8 *) arg0) + 0x3C)))) - (*((s32 *) (((s8 *) arg0) + 0x34))), temp_s4_2, &dbgTextCursorMark);
            }
                temp_v0_3 = &(*((u8 **) (((s8 *) arg0) + 0x18)))[(*((s32 *) (((s8 *) arg0) + 0x34))) + temp_s2_2];
                temp_s0_2 = *temp_v0_3;
                *temp_v0_3 = 0;
                if ((*((s32 *) (((s8 *) arg0) + 0x28))) != 0) {
            }
                dbgWindowPrint(*((s32 *) (((s8 *) arg0) + 4)), temp_s3_2, temp_s4_2, &(*((u8 **) (((s8 *) arg0) + 0x18)))[*((s32 *) (((s8 *) arg0) + 0x34))]);
                (*((u8 **) (((s8 *) arg0) + 0x18)))[(*((s32 *) (((s8 *) arg0) + 0x34))) + temp_s2_2] = temp_s0_2;
                *((s32 *) (((s8 *) arg0) + 0x20)) = (s32) ((*((s32 *) (((s8 *) arg0) + 0x20))) & (~0x20));
                break;
            case 6:
                var_s2_3 = 0;
                if (temp_s0 != 0) {
                do {
                    temp_a0_5 = &sp[var_s2_3];
                    var_s2_3 += 1;
                    *temp_a0_5 = 0x20;
                }
                while (var_s2_3 < temp_s0);
            }
                sp[var_s2_3] = 0;
                var_s2_4 = 0;
                if ((((*((s32 *) (((s8 *) arg0) + 0x38))) >= (*((s32 *) (((s8 *) arg0) + 0x34)))) ? (*((s32 *) (((s8 *) arg0) + 0x34))) : (*((s32 *) (((s8 *) arg0) + 0x38)))) > 0) {
                var_a1_3 = *((s32 *) (((s8 *) arg0) + 0x3C));
                if (var_a1_3 < (*((s32 *) (((s8 *) arg0) + 0x38)))) {
                    loop_80:
                    temp_s0_3 = temp_s4 + var_s2_4;
                    if (var_a1_3 == (*((s32 *) (((s8 *) arg0) + 0x24)))) {
                        dbgWindowPrint(*((s32 *) (((s8 *) arg0) + 4)), temp_s3, temp_s0_3, sp);
                    }
                    temp_a3_2 = *(((var_s2_4 + (*((s32 *) (((s8 *) arg0) + 0x3C)))) * 4) + (*((u8 **) (((s8 *) arg0) + 0x18))));
                    var_s2_4 += 1;
                    dbgWindowPrint(*((s32 *) (((s8 *) arg0) + 4)), temp_s3, temp_s0_3, temp_a3_2);
                    temp_a3_3 = *((s32 *) (((s8 *) arg0) + 0x38));
                    temp_a1_2 = *((s32 *) (((s8 *) arg0) + 0x34));
                    if (var_s2_4 < ((temp_a3_3 >= temp_a1_2) ? (temp_a1_2) : (temp_a3_3))) {
                        var_a1_3 = var_s2_4 + (*((s32 *) (((s8 *) arg0) + 0x3C)));
                        if (var_a1_3 < temp_a3_3) {
                            goto loop_80;
                        }
                        return;
                    }
                }
            }
                break;
            default:
                if ((*((u8 **) (((s8 *) arg0) + 0x18))) != ((void *) 0)) {
                if ((*((s32 *) (((s8 *) arg0) + 0x28))) != 0) {
                }
                if ((*((s32 *) (((s8 *) arg0) + 0))) == 2) {
                    if ((*((s32 *) (((s8 *) arg0) + 0x20))) & 4) {
                        temp_s0_4 = (*((u32 *) (((s8 *) arg0) + 0x10))) - 1;
                        dbgWindowPrint(*((s32 *) (((s8 *) arg0) + 4)), (*((s32 *) (((s8 *) arg0) + 8))) + (((u32) (temp_s0_4 - ((s32 (*)()) strlen)(*((u8 **) (((s8 *) arg0) + 0x18)), *((s32 *) (((s8 *) arg0) + 0))))) >> 1), *((s32 *) (((s8 *) arg0) + 0xC)), D_0040194C);
                    }
                    dbgWindowPrint(*((s32 *) (((s8 *) arg0) + 4)), (*((s32 *) (((s8 *) arg0) + 8))) + ((((u32) (((*((u32 *) (((s8 *) arg0) + 0x10))) - 1) - ((s32 (*)()) strlen)(*((u8 **) (((s8 *) arg0) + 0x18))))) >> 1) + 1), *((s32 *) (((s8 *) arg0) + 0xC)), *((u8 **) (((s8 *) arg0) + 0x18)));
                } else
                    if ((*((s32 *) (((s8 *) arg0) + 0x20))) & 0x20) {
                    dbgWindowPrint(*((s32 *) (((s8 *) arg0) + 4)), *((s32 *) (((s8 *) arg0) + 8)), *((s32 *) (((s8 *) arg0) + 0xC)), *((u8 **) (((s8 *) arg0) + 0x18)));
                } else {
                    dbgWindowPrint(*((s32 *) (((s8 *) arg0) + 4)), (*((s32 *) (((s8 *) arg0) + 8))) + (((u32) ((*((u32 *) (((s8 *) arg0) + 0x10))) - ((s32 (*)()) strlen)(*((u8 **) (((s8 *) arg0) + 0x18)), *((s32 *) (((s8 *) arg0) + 0))))) >> 1), *((s32 *) (((s8 *) arg0) + 0xC)), *((u8 **) (((s8 *) arg0) + 0x18)));
                }
            }
                break;
        }
    }
}
