/* Parked: score 12385. m2c's draft made to compile; not worked over yet. */
#include "common.h"
#include "slots.h"

extern s32 D_00161800;
extern void *D_00161804;
extern s32 D_00161B18;
extern s32 D_00161D68;
extern s32 D_00164F74;
extern s32 D_00165680;
extern s32 D_00165DA8;
extern s32 D_00165DC8;
extern s32 D_00166178;
extern s32 D_16F528;
extern s32 D_16F660;
extern s32 gItems;
extern s32 gSpecialBattle;

void func_00131708(void) {
    f32 sp0;
    f32 sp4;
    s32 sp10;
    s32 *var_s1;
    f32 temp_f0;
    f32 temp_f1;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    s16 temp_a0_2;
    s16 var_v0_7;
    s32 *var_v0;
    s32 *var_v0_2;
    s32 *var_v1_2;
    s32 *var_v1_3;
    s32 temp_a0;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_v0;
    s32 var_a0;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a1_4;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a2_3;
    s32 var_a2_4;
    s32 var_s3;
    s32 var_s6;
    s32 var_t1;
    s32 var_t1_2;
    s32 var_v0_10;
    s32 var_v0_11;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_8;
    s32 var_v0_9;
    s32 var_v1;
    s8 temp_v1;
    s8 temp_v1_2;
    u16 *var_v1_4;
    u16 temp_a3;
    u16 var_t2;
    u8 temp_t3;
    void *temp_s0;
    void *var_a0_2;
    void *var_a0_3;
    void *var_s1_2;
    void *var_s2;
    var_v0 = &D_16F528;
    var_v1 = 7;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 += 4;
    }
    while (var_v1 >= 0);
    var_v1_2 = &D_00165DA8;
    var_v0_2 = (&D_00165680) + 0x10;
    var_a0 = 7;
    do {
        *var_v0_2 = 0;
        var_a0 -= 1;
        *var_v1_2 = 0;
        var_v0_2 += 8;
        var_v1_2 += 4;
    }
    while (var_a0 >= 0);
    *((s32 *) (((u8 *) (&D_00165680)) + 0)) = 0;
    D_00165DC8 = 0;
    *((s32 *) (((u8 *) (&D_00165680)) + 0xC)) = 0;
    *((s32 *) (((u8 *) (&D_00165680)) + 4)) = 0;
    *((s32 *) (((u8 *) (&D_00165680)) + 8)) = 0;
    if (D_00161800 == 0) {
        *((s32 *) 0x16F660) = 0x64;
        *((s32 *) (((u8 *) (&D_16F660)) + 4)) = 0x1F4;
    } else {
        *((s32 *) 0x16F660) = (s32) (*((s32 *) (((u8 *) D_00161804) + 0x218)));
        *((s32 *) (((u8 *) (&D_16F660)) + 4)) = (s32) (*((s32 *) (((u8 *) D_00161804) + 0x214)));
    }
    var_s1 = &D_00161B18;
    var_v1_3 = &D_00166178;
    var_s6 = 0;
    var_t1 = 3;
    do {
        if ((*((s32 *) (((u8 *) var_s1) + 0x48))) >= 0x40) {
            var_s6 += *var_v1_3;
        }
        var_v1_3 += 4;
        var_t1 -= 1;
        var_s1 += 0x254;
    }
    while (var_t1 >= 0);
    var_s1_2 = (&D_00161B18) + 0x950;
    sp10 = var_s6 - 0x78;
    var_t1_2 = 4;
    do {
        *((s32 *) (((u8 *) var_s1_2) + 0x250)) = 0;
        if ((*((s32 *) (((u8 *) var_s1_2) + 0x48))) > 0) {
            temp_s0 = *((void **) (((u8 *) var_s1_2) + 0x120));
            temp_t3 = (u8) (*((s8 *) (((u8 *) temp_s0) + 0xC1)));
            if ((*((s8 *) (((u8 *) temp_s0) + 0xC1))) == 0x78) {
                temp_a1 = var_t1_2 - 1;
                var_a2 = temp_a1 < 4;
                var_t2 = *((u16 *) (((u8 *) temp_s0) + 0xBE));
                if (var_a2 == 0) {
                    if ((*((u16 *) ((&D_00161D68) + (temp_a1 * 0x254)))) != ((s16) var_t2)) {
                        var_s3 = var_t1_2 + 1;
                        var_s2 = var_s1_2 + 0x254;
                        var_a1 = temp_a1 - 1;
                        loop_17:
                        var_a2 = var_a1 < 4;
                        if (var_a2 == 0) {
                            var_a1 -= 1;
                            if ((*((u16 *) ((&D_00161D68) + (var_a1 * 0x254)))) == ((s16) var_t2)) {
                                goto block_21;
                            }
                            goto loop_17;
                        }
                        goto block_24;
                    }
                    var_s3 = var_t1_2 + 1;
                    var_s2 = var_s1_2 + 0x254;
                    block_21:
                    var_v0_3 = var_t2 << 0x10;
                    if (var_a2 != 0) {
                        goto block_25;
                    }
                    goto block_35;
                }
                var_s3 = var_t1_2 + 1;
                var_s2 = var_s1_2 + 0x254;
                block_24:
                var_v0_3 = var_t2 << 0x10;
                block_25:
                temp_a0 = var_v0_3 >> 0x10;
                if ((*((u16 *) (temp_a0 + (&D_00164F74)))) <= 0) {
                    var_a1_2 = 0;
                    var_a0_2 = (&D_00161B18) + 0x174;
                    loop_27:
                    var_a2_2 = var_a1_2 < 4;
                    if (((((((*((s32 *) (((u8 *) var_a0_2) + (-0x14)))) != temp_a0) && ((*((s32 *) (((u8 *) var_a0_2) + (-0x10)))) != temp_a0)) && ((*((s32 *) (((u8 *) var_a0_2) + (-0xC)))) != temp_a0)) && ((*((s32 *) (((u8 *) var_a0_2) + (-8)))) != temp_a0)) && ((*((s32 *) (((u8 *) var_a0_2) + (-4)))) != temp_a0)) && ((*((s32 *) (((u8 *) var_a0_2) + 0))) != temp_a0)) {
                        var_a1_2 += 1;
                        var_a2_2 = var_a1_2 < 4;
                        var_a0_2 += 0x254;
                        if (var_a2_2 != 0) {
                            goto loop_27;
                        }
                    }
                    var_v0_4 = (*((u8 *) (((u8 *) temp_s0) + 0xC0))) << 0x18;
                    if (var_a2_2 != 0) {
                        goto block_35;
                    }
                } else {
                    block_35:
                    *((u16 *) (((u8 *) temp_s0) + 0xBE)) = 0U;
                    var_t2 = 0;
                    goto block_37;
                }
            } else {
                var_t2 = *((u16 *) (((u8 *) temp_s0) + 0xBE));
                var_s3 = var_t1_2 + 1;
                var_s2 = var_s1_2 + 0x254;
                block_37:
                var_v0_4 = (*((u8 *) (((u8 *) temp_s0) + 0xC0))) << 0x18;
            }
            var_v0_5 = temp_t3 << 0x18;
            if ((var_v0_4 >> 0x18) == 0x78) {
                var_a2_3 = var_t1_2 - 1;
                var_a1_3 = var_a2_3 < 4;
                temp_a3 = *((u16 *) (((u8 *) temp_s0) + 0xBC));
                if (var_a1_3 == 0) {
                    temp_a0_2 = (s16) (*((u16 *) (((u8 *) temp_s0) + 0xBC)));
                    if ((*((u16 *) ((&D_00161D68) + (var_a2_3 * 0x254)))) != temp_a0_2) {
                        var_v1_4 = ((var_a2_3 * 0x254) + 0x250) + (&D_00161B18);
                        loop_42:
                        var_a2_3 -= 1;
                        var_a1_3 = var_a2_3 < 4;
                        var_v1_4 -= 0x254;
                        if (var_a1_3 == 0) {
                            if ((*var_v1_4) == temp_a0_2) {
                                goto block_44;
                            }
                            goto loop_42;
                        }
                        goto block_46;
                    }
                    block_44:
                    var_v0_6 = temp_a3 << 0x10;
                    if (var_a1_3 != 0) {
                        goto block_47;
                    }
                    goto block_57;
                }
                block_46:
                var_v0_6 = temp_a3 << 0x10;
                block_47:
                temp_a0_3 = var_v0_6 >> 0x10;
                if ((*((u16 *) (temp_a0_3 + (&D_00164F74)))) <= 0) {
                    var_a2_4 = 0;
                    var_a0_3 = (&D_00161B18) + 0x174;
                    loop_49:
                    var_a1_4 = var_a2_4 < 4;
                    if (((((((*((s32 *) (((u8 *) var_a0_3) + (-0x14)))) != temp_a0_3) && ((*((s32 *) (((u8 *) var_a0_3) + (-0x10)))) != temp_a0_3)) && ((*((s32 *) (((u8 *) var_a0_3) + (-0xC)))) != temp_a0_3)) && ((*((s32 *) (((u8 *) var_a0_3) + (-8)))) != temp_a0_3)) && ((*((s32 *) (((u8 *) var_a0_3) + (-4)))) != temp_a0_3)) && ((*((s32 *) (((u8 *) var_a0_3) + 0))) != temp_a0_3)) {
                        var_a2_4 += 1;
                        var_a1_4 = var_a2_4 < 4;
                        var_a0_3 += 0x254;
                        if (var_a1_4 != 0) {
                            goto loop_49;
                        }
                    }
                    var_v0_5 = temp_t3 << 0x18;
                    if (var_a1_4 != 0) {
                        goto block_57;
                    }
                } else {
                    block_57:
                    *((u16 *) (((u8 *) temp_s0) + 0xBC)) = 0U;
                    var_v0_5 = temp_t3 << 0x18;
                }
            }
            temp_v0 = var_v0_5 >> 0x18;
            if (temp_v0 < 0x79) {
                var_f0 = (f32) (temp_v0 + var_s6);
            } else {
                var_f0 = ((f32) (temp_v0 + sp10)) * 0.1f;
            }
            sp4 = var_f0;
            temp_v1 = (s8) (*((u8 *) (((u8 *) temp_s0) + 0xC0)));
            if (temp_v1 >= 0x79) {
                var_f0_2 = ((f32) (temp_v1 + sp10)) * 0.1f;
            } else {
                var_f0_2 = (f32) (temp_v1 + var_s6);
            }
            sp0 = var_f0_2;
            if ((var_t2 != 0) && (((((f32) (*((s32 (**)()) syRandSlot))()) * 0.000030517578f) * 99.9f) < sp4)) {
                var_v0_7 = (s16) (*((u16 *) (((u8 *) temp_s0) + 0xBE)));
                goto block_81;
            }
            if ((((s16) (*((u16 *) (((u8 *) temp_s0) + 0xBC)))) != 0) && (((((f32) (*((s32 (**)()) syRandSlot))()) * 0.000030517578f) * 99.9f) < sp0)) {
                var_v0_7 = (s16) (*((u16 *) (((u8 *) temp_s0) + 0xBC)));
                goto block_81;
            }
            temp_a0_4 = *((s32 *) (((u8 *) temp_s0) + 0xB8));
            if (temp_a0_4 >= (*((s32 *) (((u8 *) (&D_16F660)) + 4)))) {
                var_v0_8 = 2;
                goto block_75;
            }
            var_v0_8 = 1;
            if (temp_a0_4 >= (*((s32 *) 0x16F660))) {
                block_75:
                *((s32 *) (((u8 *) var_s1_2) + 0x250)) = var_v0_8;
            }
            var_v0_7 = 3;
            if ((*((s32 *) (((u8 *) temp_s0) + 0xB8))) > 0) {
                temp_f0 = ((f32) (*((s32 (**)()) syRandSlot))(*((s32 *) (((u8 *) temp_s0) + 0xB8)), &D_16F660)) * 0.000030517578f;
                if (temp_f0 < 0.01f) {
                    var_v0_7 = (*((s32 *) (((u8 *) var_s1_2) + 0x250))) + 0x20000;
                    goto block_81;
                }
                if (temp_f0 < 0.05f) {
                    var_v0_7 = (*((s32 *) (((u8 *) var_s1_2) + 0x250))) + 0x10000;
                    goto block_81;
                }
            } else {
                block_81:
                *((s32 *) (((u8 *) var_s1_2) + 0x250)) = (s32) var_v0_7;
            }
            var_t1_2 = var_s3;
            if ((*((s32 *) (((u8 *) var_s1_2) + 0x250))) >= 3) {
                temp_f1 = ((f32) (*((s32 (**)()) syRandSlot))()) * 0.000030517578f;
                if (gSpecialBattle == 0x69) {
                    *((s32 *) (((u8 *) var_s1_2) + 0x250)) = (s32) ((*((s32 *) (((u8 *) var_s1_2) + 0x250))) + 0x20000);
                    goto block_108;
                }
                temp_a1_2 = *((s32 *) (((u8 *) var_s1_2) + 0x250));
                temp_v1_2 = *((s8 *) (((u8 *) ((temp_a1_2 * 0x50) + gItems)) + 0x3B));
                if (temp_v1_2 != 1) {
                    if (temp_v1_2 >= 2)
                        if (temp_v1_2 != 2) {
                        var_t1_2 = var_s3;
                        if (temp_v1_2 == 3) {
                            var_v0_9 = temp_a1_2 + 0x30000;
                            if (!(temp_f1 < 0.95f)) {
                                var_v0_10 = temp_a1_2 + 0x20000;
                                if (!(temp_f1 < 0.99f)) {
                                    var_v0_11 = temp_a1_2 + 0x10000;
                                    goto block_106;
                                }
                                goto block_103;
                            }
                            goto block_101;
                            goto block_108;
                        }
                    } else {
                        var_v0_9 = temp_a1_2 + 0x30000;
                        if (!(temp_f1 < 0.05f)) {
                            var_v0_10 = temp_a1_2 + 0x20000;
                            if (!(temp_f1 < 0.65f)) {
                                var_f0_3 = 0.9f;
                                goto block_105;
                            }
                            goto block_103;
                        }
                        goto block_101;
                        goto block_108;
                    } else {
                        var_t1_2 = var_s3;
                        if (temp_v1_2 != 0) {
                        } else {
                            var_v0_9 = temp_a1_2 + 0x30000;
                            if (temp_f1 < 0.01f) {
                                goto block_101;
                            }
                            var_v0_10 = temp_a1_2 + 0x20000;
                            if (temp_f1 < 0.05f) {
                                goto block_103;
                            }
                            var_f0_3 = 0.4f;
                            goto block_105;
                            goto block_108;
                        }
                    }
                } else {
                    var_v0_9 = temp_a1_2 + 0x30000;
                    if (!(temp_f1 < 0.02f)) {
                        var_v0_10 = temp_a1_2 + 0x20000;
                        if (!(temp_f1 < 0.12f)) {
                            var_f0_3 = 0.8f;
                            block_105:
                            var_v0_11 = temp_a1_2 + 0x10000;
                            if (temp_f1 < var_f0_3) {
                                block_106:
                                *((s32 *) (((u8 *) var_s1_2) + 0x250)) = var_v0_11;
                            }
                        } else {
                            block_103:
                            *((s32 *) (((u8 *) var_s1_2) + 0x250)) = var_v0_10;
                        }
                    } else {
                        block_101:
                        *((s32 *) (((u8 *) var_s1_2) + 0x250)) = var_v0_9;
                    }
                    goto block_108;
                }
            }
        } else {
            var_s3 = var_t1_2 + 1;
            var_s2 = var_s1_2 + 0x254;
            block_108:
            var_t1_2 = var_s3;
        }
        var_s1_2 = var_s2;
    }
    while (var_t1_2 < 0xC);
}
