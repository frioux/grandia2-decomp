/* Parked: score 27161. m2c's draft made to compile; not worked over yet. */
#include "common.h"
#include "slots.h"

extern s32 D_00108040;
extern s32 D_00161B00;
extern s32 btlActingUnit;
extern f32 D_001656D0;
extern s32 D_00165F38;
extern s32 D_00165F68;
extern s32 D_00165F98;
extern s32 D_00166188;
extern s32 D_00166198;
extern s32 D_00167630;
extern s32 gItems;
extern s32 gPartyMoves;

void func_0011E488(void *arg0, void *arg1) {
    f32 temp_f6;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f1;
    f32 var_f20;
    f32 var_f21;
    f32 var_f2;
    f32 var_f3;
    f32 var_f4;
    f32 var_f7;
    s16 temp_a1_3;
    s16 temp_v1_7;
    s16 var_v0_3;
    s32 *temp_a0_2;
    s32 *temp_a0_5;
    s32 *temp_a0_8;
    s32 temp_a0;
    s32 temp_a0_6;
    s32 temp_a0_9;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_11;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_9;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_s1;
    s32 var_t1;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_4;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v1;
    s8 temp_a0_3;
    s8 temp_a3_2;
    s8 temp_v1_10;
    s8 temp_v1_2;
    s8 temp_v1_8;
    s8 var_a0;
    s8 var_a3;
    u8 temp_a1;
    u8 temp_a1_2;
    u8 var_v0_5;
    void *temp_a0_4;
    void *temp_a0_7;
    void *temp_a1_4;
    void *temp_a3;
    void *temp_s1;
    void *temp_s1_2;
    void *temp_s2;
    void *temp_s3;
    void *temp_t0;
    void *temp_t1;
    void *temp_t2;
    void *var_a1;

    var_a1 = arg1;
    (*(s32 *)((u8 *)(arg0) + 0x10)) = 0x41;
    temp_t2 = (*(void **)((u8 *)(arg0) + 0));
    (*(s32 *)((u8 *)(arg0) + 0x3C)) = -1;
    (*(s32 *)((u8 *)(arg0) + 0x40)) = (s32) (((s32) D_00108040 >> 0x14) & 1);
    temp_s3 = temp_t2 + 0x124;
    (*(s32 *)((u8 *)(arg0) + 0x18)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x14)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x30)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x28)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x24)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x38)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x44)) = 0;
    var_f20 = 0.0f;
    temp_t1 = (*(void **)((u8 *)(arg0) + 4));
    temp_s2 = temp_t1 + 0x124;
    (*(f32 *)((u8 *)(arg0) + 0x1C)) = 0.0f;
    (*(f32 *)((u8 *)(arg0) + 0x34)) = 0.0f;
    if ((*(s32 *)((u8 *)(temp_t2) + 0)) < 4) {
        temp_v1 = (*(s32 *)((u8 *)(temp_t2) + 0x48));
        if ((u32) (temp_v1 - 0x85) < 2U) {
            (*(s32 *)((u8 *)(arg0) + 0x20)) = 5;
            temp_a0 = (*(s32 *)((u8 *)(temp_s3) + 0x3C));
            var_f21 = (f32) (*(s32 *)((u8 *)(temp_s2) + 0x30)) * *(s32 *)((((*(s32 *)((u8 *)(temp_s2) + 0xE8)) + 5) * 4) + &D_00167630);
            if (temp_a0 > 0) {
                var_a1 = gItems + (*(s32 *)((u8 *)(((temp_a0 * 0x50) + gItems)) + 0x44));
                temp_v1_2 = (*(s8 *)((u8 *)(var_a1) + 0xB));
                if (temp_v1_2 == 0) {
                    var_a0 = (*(s8 *)((u8 *)(var_a1) + 0xC));
                    var_v1 = 1;
                    if (var_a0 != 0) {
                        var_v0 = (*(s32 *)((u8 *)(temp_s2) + 0x88));
                        goto block_15;
                    }
                    var_a0 = (*(s8 *)((u8 *)(var_a1) + 0xD));
                    var_v1 = 2;
                    if (var_a0 != 0) {
                        var_v0 = (*(s32 *)((u8 *)(temp_s2) + 0x8C));
                        goto block_15;
                    }
                    var_a0 = (*(s8 *)((u8 *)(var_a1) + 0xE));
                    var_v1 = 3;
                    if (var_a0 != 0) {
                        var_v0 = (*(s32 *)((u8 *)(temp_s2) + 0x90));
                        goto block_15;
                    }
                    var_a0 = (*(s8 *)((u8 *)(var_a1) + 0xF));
                    var_v1 = 4;
                    if (var_a0 != 0) {
                        var_v0 = (*(s32 *)((u8 *)(temp_s2) + 0x94));
block_15:
                        (*(s32 *)((u8 *)(arg0) + 0x3C)) = var_v1;
                        var_v0_2 = var_a0 * var_v0;
                        goto block_16;
                    }
                } else {
                    (*(s32 *)((u8 *)(arg0) + 0x3C)) = 0;
                    var_v0_2 = temp_v1_2 * (*(s32 *)((u8 *)(temp_s2) + 0x84));
block_16:
                    var_f20 = (f32) var_v0_2;
                }
                if ((*(s8 *)((u8 *)(var_a1) + 0xA)) == (*(s8 *)((u8 *)((*(void **)((u8 *)(temp_t1) + 0x120))) + 0x79))) {
                    var_f21 = 0.0f;
                    (*(s32 *)((u8 *)(arg0) + 0x20)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x20)) | 0x1000);
                }
                (*(f32 *)((u8 *)(arg0) + 0x34)) = (f32) (*(s8 *)((u8 *)(var_a1) + 0x11));
                (*(s32 *)((u8 *)(arg0) + 0x38)) = (s32) (*(s8 *)((u8 *)(var_a1) + 0x10));
            }
            if ((var_f20 > 0.0f) && (temp_v1_3 = (*(s32 *)((u8 *)(arg0) + 0x20)), ((temp_v1_3 & 0x1000) == 0))) {
                temp_a0_2 = (*(s32 **)((u8 *)(temp_t2) + 0x120));
                (*(s32 *)((u8 *)(arg0) + 0x20)) = (s32) (temp_v1_3 | 0x2000);
                if (*temp_a0_2 == 3) {
                    D_001656D0 += ((f32) (*(s32 (**)())syRandSlot)(temp_a0_2, var_a1) * 0.000030517578f * 5.0f) + 5.0f;
                }
            } else if (var_f20 < 0.0f) {
                (*(s32 *)((u8 *)(arg0) + 0x20)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x20)) | 0x1000);
            }
            (*(s32 *)((u8 *)(arg0) + 0x24)) = (s32) -*(s32 *)(((*(s32 *)((u8 *)((*(void **)((u8 *)(arg0) + 0))) + 0)) * 4) + &D_00165F68);
            (*(s32 *)((u8 *)(arg0) + 0x28)) = (s32) -*(s32 *)(((*(s32 *)((u8 *)((*(void **)((u8 *)(arg0) + 0))) + 0)) * 4) + &D_00165F98);
            var_f20 = ((((f32) (*(s32 *)((u8 *)(temp_s3) + 4)) * 5.0f) + ((f32) (*(s32 *)((u8 *)(temp_s3) + 0x2C)) * *(s32 *)((((*(s32 *)((u8 *)(temp_s3) + 0xE4)) + 5) * 4) + &D_00167630))) - var_f21) * ((100.0f - var_f20) * 0.01f);
            temp_a3 = D_00161B00 + ((*(s32 *)(*(s32 **)((u8 *)((*(void **)((u8 *)(arg0) + 0))) + 0x120)) * 0x50) - 0x50);
            if ((*(s32 *)((u8 *)((*(void **)((u8 *)(arg0) + 0))) + 0x48)) == 0x86) {
                var_f20 *= 1.5f;
                (*(s32 *)((u8 *)(arg0) + 0x14)) = (s32) ((*(s16 *)((u8 *)(temp_a3) + 0x16)) + *(s32 *)(((*(s32 *)((u8 *)((*(void **)((u8 *)(arg0) + 0))) + 0)) * 4) + &D_00166188));
                (*(s32 *)((u8 *)(arg0) + 0x18)) = (s32) ((*(s16 *)((u8 *)(temp_a3) + 0x18)) + *(s32 *)(((*(s32 *)((u8 *)((*(void **)((u8 *)(arg0) + 0))) + 0)) * 4) + &D_00166188));
                (*(s32 *)((u8 *)(arg0) + 0x10)) = 0x42;
                (*(f32 *)((u8 *)(arg0) + 0x1C)) = (f32) ((f32) (*(s16 *)((u8 *)(temp_a3) + 0x4C)) * (*(f32 *)((u8 *)(temp_s2) + 0xC8)));
            } else {
                (*(s32 *)((u8 *)(arg0) + 0x14)) = (s32) (*(s16 *)((u8 *)(temp_a3) + 0x12));
                if ((*(s32 *)((u8 *)(temp_s3) + 0x124)) != 0) {
                    var_v0_3 = (*(s16 *)((u8 *)(temp_a3) + 0x48));
                } else {
                    var_v0_3 = (*(s16 *)((u8 *)(temp_a3) + 0x4A));
                }
                (*(f32 *)((u8 *)(arg0) + 0x1C)) = (f32) ((f32) var_v0_3 * (*(f32 *)((u8 *)(temp_s2) + 0xC8)));
                if ((*(s32 *)((u8 *)((*(void **)((u8 *)(arg0) + 0))) + 0x248)) > 0) {
                    (*(f32 *)((u8 *)(arg0) + 0x34)) = 0.0f;
                    (*(s32 *)((u8 *)(arg0) + 0x28)) = 0;
                    (*(s32 *)((u8 *)(arg0) + 0x24)) = 0;
                }
            }
        } else {
            temp_v1_4 = (*(s32 *)((u8 *)(temp_t2) + 0x78));
            if (temp_v1 == 0xA3) {
                var_a2 = gItems;
                temp_a3_2 = (*(s8 *)((u8 *)((*(void **)((u8 *)(temp_t1) + 0x120))) + 0x79));
                temp_s1 = var_a2 + (*(s32 *)((u8 *)(((temp_v1_4 * 0x50) + var_a2)) + 0x48));
                var_f4 = 0.0f;
                if ((*(s8 *)((u8 *)(temp_s1) + 0xC)) != temp_a3_2) {
                    var_f4 = 1.0f;
                } else {
                    (*(s32 *)((u8 *)(arg0) + 0x20)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x20)) | 0x1000);
                }
                (*(s32 *)((u8 *)(arg0) + 0x20)) = (s32) (*(s8 *)((u8 *)(temp_s1) + 0));
                temp_a0_3 = (*(s8 *)((u8 *)(temp_s1) + 0));
                if (temp_a0_3 != 5) {
                    if (temp_a0_3 != 6) {
                        (*(s32 *)((u8 *)(arg0) + 0x40)) = 1;
                        var_f20 = (f32) (*(s16 *)((u8 *)(temp_s1) + 2));
                    } else {
                        var_a2 = (s32) (*(s16 *)((u8 *)(temp_s1) + 2));
                        var_f1 = (f32) var_a2 - ((f32) (*(s32 *)((u8 *)(temp_s2) + 0x28)) * var_f4);
                        var_f0 = (f32) (0x64 - ((s8) (*(u8 *)((u8 *)(temp_s1) + 0x15)) * (*(s32 *)((u8 *)((temp_s2 + ((*(s8 *)((u8 *)(temp_s1) + 0x14)) * 4))) + 0x84)))) * 0.01f;
                        goto block_43;
                    }
                } else {
                    var_a2 = (s8) (*(u8 *)((u8 *)(temp_s1) + 0x15)) * (*(s32 *)((u8 *)((temp_s2 + ((*(s8 *)((u8 *)(temp_s1) + 0x14)) * 4))) + 0x84));
                    var_f1 = (f32) (*(s16 *)((u8 *)(temp_s1) + 2)) - ((f32) (*(s32 *)((u8 *)(temp_s2) + 0x30)) * *(s32 *)((((*(s32 *)((u8 *)(temp_s2) + 0xE8)) + 5) * 4) + &D_00167630) * var_f4);
                    var_f0 = (f32) (0x64 - var_a2) * 0.01f;
block_43:
                    var_f20 = var_f1 * var_f0;
                }
                temp_a0_4 = temp_s2 + 0x84;
                if (((*(u8 *)((u8 *)(temp_s1) + 0x15)) << 0x18) > 0) {
                    (*(s32 *)((u8 *)(arg0) + 0x3C)) = (s32) (*(s8 *)((u8 *)(temp_s1) + 0x14));
                    temp_a1 = (u8) (*(s8 *)((u8 *)(temp_s1) + 0x14));
                    if (*(s32 *)(temp_a0_4 + ((*(s8 *)((u8 *)(temp_s1) + 0x14)) * 4)) > 0) {
                        temp_v1_5 = (*(s32 *)((u8 *)(arg0) + 0x20));
                        var_v0_4 = temp_a1 << 0x18;
                        if (!(temp_v1_5 & 0x1000)) {
                            temp_a0_5 = (*(s32 **)((u8 *)(temp_t2) + 0x120));
                            (*(s32 *)((u8 *)(arg0) + 0x20)) = (s32) (temp_v1_5 | 0x2000);
                            if (*temp_a0_5 == 3) {
                                D_001656D0 += ((f32) (*(s32 (**)())syRandSlot)(temp_a0_5, (void *) temp_a1, var_a2, temp_a3_2) * 0.000030517578f * 10.0f) + 10.0f;
                            }
                        } else {
                            goto block_50;
                        }
                    } else {
                        var_v0_4 = temp_a1 << 0x18;
block_50:
                        if (*(s32 *)(temp_a0_4 + (var_v0_4 >> 0x16)) < 0) {
                            (*(s32 *)((u8 *)(arg0) + 0x20)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x20)) | 0x1000);
                        }
                    }
                }
                (*(s32 *)((u8 *)(arg0) + 0x24)) = (s32) (*(s8 *)((u8 *)(temp_s1) + 0x18));
                (*(s32 *)((u8 *)(arg0) + 0x28)) = (s32) (*(s8 *)((u8 *)(temp_s1) + 0x19));
                (*(s32 *)((u8 *)(arg0) + 0x2C)) = (s32) (*(s8 *)((u8 *)(temp_s1) + 0x1A));
                (*(s32 *)((u8 *)(arg0) + 0x30)) = (s32) (*(s8 *)((u8 *)(temp_s1) + 0x1B));
                (*(f32 *)((u8 *)(arg0) + 0x34)) = (f32) (*(s8 *)((u8 *)(temp_s1) + 0x17));
                (*(s32 *)((u8 *)(arg0) + 0x38)) = (s32) (*(s8 *)((u8 *)(temp_s1) + 0x16));
                if ((*(s8 *)((u8 *)(temp_s1) + 0xD)) != 0) {
                    (*(s32 *)((u8 *)(arg0) + 0x10)) = 0x42;
                }
                (*(s32 *)((u8 *)(arg0) + 0x14)) = (s32) (*(s16 *)((u8 *)(temp_s1) + 0xE));
                (*(s32 *)((u8 *)(arg0) + 0x18)) = (s32) (*(s16 *)((u8 *)(temp_s1) + 0x10));
                (*(f32 *)((u8 *)(arg0) + 0x1C)) = (f32) ((f32) (*(s16 *)((u8 *)(temp_s1) + 0x12)) * (*(f32 *)((u8 *)(temp_s2) + 0xC8)));
                var_v0_5 = (*(u8 *)((u8 *)(temp_s1) + 0x1D));
                goto block_124;
            }
            var_a2_2 = gPartyMoves;
            var_a3 = (*(s8 *)((u8 *)((*(void **)((u8 *)(temp_t1) + 0x120))) + 0x79));
            temp_s1_2 = var_a2_2 + (temp_v1_4 * 0x6C);
            var_f7 = 0.0f;
            if ((*(s8 *)((u8 *)(temp_s1_2) + 0x26)) != var_a3) {
                var_f7 = 1.0f;
            } else {
                (*(s32 *)((u8 *)(arg0) + 0x20)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x20)) | 0x1000);
            }
            (*(s32 *)((u8 *)(arg0) + 0x20)) = (s32) (*(s8 *)((u8 *)(temp_s1_2) + 0x16));
            temp_v1_6 = (*(s32 *)((u8 *)(temp_t2) + 0x78));
            temp_a0_6 = temp_v1_6 < 0x29;
            if (temp_a0_6 == 0) {
                goto block_78;
            }
            if (!((*(s32 *)((u8 *)(temp_t1) + 0x64)) & 0x800)) {
                var_t1 = 0;
                if (temp_a0_6 != 0) {
                    if (temp_v1_6 < 5) {
                        var_f0_2 = (f32) ((*(s16 *)((u8 *)(temp_s1_2) + 0x1A)) + ((*(s16 *)((u8 *)(temp_s1_2) + 0x42)) * (*(s32 *)((u8 *)(temp_t2) + 0x1C4))));
                    } else if (temp_v1_6 < 0xA) {
                        var_f0_2 = (f32) ((*(s16 *)((u8 *)(temp_s1_2) + 0x1A)) + ((*(s16 *)((u8 *)(temp_s1_2) + 0x42)) * (*(s32 *)((u8 *)(temp_t2) + 0x1C8))));
                    } else if (temp_v1_6 < 0x10) {
                        var_f0_2 = (f32) ((*(s16 *)((u8 *)(temp_s1_2) + 0x1A)) + ((*(s16 *)((u8 *)(temp_s1_2) + 0x42)) * (*(s32 *)((u8 *)(temp_t2) + 0x1D8))));
                    } else if (temp_v1_6 < 0x15) {
                        var_f0_2 = (f32) ((*(s16 *)((u8 *)(temp_s1_2) + 0x1A)) + ((*(s16 *)((u8 *)(temp_s1_2) + 0x42)) * (*(s32 *)((u8 *)(temp_t2) + 0x1CC))));
                    } else if (temp_v1_6 < 0x19) {
                        var_f0_2 = (f32) ((*(s16 *)((u8 *)(temp_s1_2) + 0x1A)) + ((*(s16 *)((u8 *)(temp_s1_2) + 0x42)) * (*(s32 *)((u8 *)(temp_t2) + 0x1DC))));
                    } else if (temp_v1_6 < 0x1E) {
                        var_f0_2 = (f32) ((*(s16 *)((u8 *)(temp_s1_2) + 0x1A)) + ((*(s16 *)((u8 *)(temp_s1_2) + 0x42)) * (*(s32 *)((u8 *)(temp_t2) + 0x1D0))));
                    } else {
                        temp_v1_7 = (*(s16 *)((u8 *)(temp_s1_2) + 0x42));
                        if (temp_v1_6 < 0x24) {
                            var_f0_2 = (f32) ((*(s16 *)((u8 *)(temp_s1_2) + 0x1A)) + (temp_v1_7 * (*(s32 *)((u8 *)(temp_t2) + 0x1E0))));
                        } else {
                            var_f0_2 = (f32) ((*(s16 *)((u8 *)(temp_s1_2) + 0x1A)) + (temp_v1_7 * (*(s32 *)((u8 *)(temp_t2) + 0x1D4))));
                        }
                    }
                } else {
block_78:
                    var_a2_2 = (*(s32 *)((u8 *)(temp_t2) + 0x7C));
                    var_t1 = *(s32 *)(((*(s32 *)((u8 *)(temp_t2) + 0)) * 4) + &D_00165F38);
                    var_f0_2 = (f32) ((*(s16 *)((u8 *)(temp_s1_2) + 0x1A)) + ((*(s16 *)((u8 *)(temp_s1_2) + 0x42)) * var_a2_2));
                }
                temp_f6 = var_f0_2 * 0.01f;
                temp_v1_8 = (*(s8 *)((u8 *)(temp_s1_2) + 0x16));
                switch (temp_v1_8) {                
                default:                            
                    var_f20 = (f32) ((*(s32 *)((u8 *)(temp_s3) + 0x28)) + (*(s16 *)((u8 *)(temp_s1_2) + 0x18))) * temp_f6;
                    break;
                case 5:                             
                    var_a3 = (s8) (*(s16 *)((u8 *)(temp_s1_2) + 0x18));
                    var_a2_2 = (s32) &D_00167630;
                    var_f20 = ((((f32) (*(s32 *)((u8 *)(temp_s3) + 4)) * 5.0f) + ((f32) ((*(s32 *)((u8 *)(temp_s3) + 0x2C)) + var_a3 + var_t1) * *(s32 *)((((*(s32 *)((u8 *)(temp_s3) + 0xE4)) + 5) * 4) + (s32) &D_00167630))) - ((f32) (*(s32 *)((u8 *)(temp_s2) + 0x30)) * *(s32 *)((((*(s32 *)((u8 *)(temp_s2) + 0xE8)) + 5) * 4) + (s32) &D_00167630) * var_f7)) * temp_f6 * ((f32) (0x64 - ((*(s8 *)((u8 *)(temp_s1_2) + 0x2F)) * (*(s32 *)((u8 *)((temp_s2 + ((*(s8 *)((u8 *)(temp_s1_2) + 0x2E)) * 4))) + 0x84)))) * 0.01f);
                    break;
                case 6:                             
                    var_f20 = ((((f32) (*(s32 *)((u8 *)(temp_s3) + 4)) * 5.0f) + (f32) ((*(s32 *)((u8 *)(temp_s3) + 0x24)) + (*(s16 *)((u8 *)(temp_s1_2) + 0x18)) + var_t1)) - ((f32) (*(s32 *)((u8 *)(temp_s2) + 0x28)) * var_f7)) * temp_f6 * ((f32) (0x64 - ((*(s8 *)((u8 *)(temp_s1_2) + 0x2F)) * (*(s32 *)((u8 *)((temp_s2 + ((*(s8 *)((u8 *)(temp_s1_2) + 0x2E)) * 4))) + 0x84)))) * 0.01f);
                    break;
                case 4:                             
                    (*(s32 *)((u8 *)(arg0) + 0x40)) = 1;
                    var_f20 = (f32) (*(s16 *)((u8 *)(temp_s1_2) + 0x18));
                    break;
                }
                temp_a0_7 = temp_s2 + 0x84;
                if (((u8) (*(s8 *)((u8 *)(temp_s1_2) + 0x2F)) << 0x18) > 0) {
                    (*(s32 *)((u8 *)(arg0) + 0x3C)) = (s32) (*(s8 *)((u8 *)(temp_s1_2) + 0x2E));
                    temp_a1_2 = (u8) (*(s8 *)((u8 *)(temp_s1_2) + 0x2E));
                    if (*(s32 *)(temp_a0_7 + ((*(s8 *)((u8 *)(temp_s1_2) + 0x2E)) * 4)) > 0) {
                        temp_v1_9 = (*(s32 *)((u8 *)(arg0) + 0x20));
                        var_v0_6 = temp_a1_2 << 0x18;
                        if (!(temp_v1_9 & 0x1000)) {
                            temp_a0_8 = (*(s32 **)((u8 *)(temp_t2) + 0x120));
                            (*(s32 *)((u8 *)(arg0) + 0x20)) = (s32) (temp_v1_9 | 0x2000);
                            if (*temp_a0_8 == 3) {
                                D_001656D0 += ((f32) (*(s32 (**)())syRandSlot)(temp_a0_8, (void *) temp_a1_2, var_a2_2, var_a3) * 0.000030517578f * 10.0f) + 10.0f;
                            }
                        } else {
                            goto block_95;
                        }
                    } else {
                        var_v0_6 = temp_a1_2 << 0x18;
block_95:
                        if (*(s32 *)(temp_a0_7 + (var_v0_6 >> 0x16)) < 0) {
                            (*(s32 *)((u8 *)(arg0) + 0x20)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x20)) | 0x1000);
                        }
                    }
                }
                (*(s32 *)((u8 *)(arg0) + 0x24)) = (s32) (*(s8 *)((u8 *)(temp_s1_2) + 0x32));
                (*(s32 *)((u8 *)(arg0) + 0x28)) = (s32) (*(s8 *)((u8 *)(temp_s1_2) + 0x33));
                (*(s32 *)((u8 *)(arg0) + 0x2C)) = (s32) (*(s8 *)((u8 *)(temp_s1_2) + 0x34));
                (*(s32 *)((u8 *)(arg0) + 0x30)) = (s32) (*(s8 *)((u8 *)(temp_s1_2) + 0x35));
                (*(f32 *)((u8 *)(arg0) + 0x34)) = (f32) (*(s8 *)((u8 *)(temp_s1_2) + 0x31));
                (*(s32 *)((u8 *)(arg0) + 0x38)) = (s32) (*(u8 *)((u8 *)(temp_s1_2) + 0x30));
                if ((*(s8 *)((u8 *)(temp_s1_2) + 0x27)) != 0) {
                    (*(s32 *)((u8 *)(arg0) + 0x10)) = 0x42;
                }
                (*(s32 *)((u8 *)(arg0) + 0x14)) = (s32) (*(s16 *)((u8 *)(temp_s1_2) + 0x28));
                temp_a1_3 = (*(s16 *)((u8 *)(temp_s1_2) + 0x2A));
                (*(s32 *)((u8 *)(arg0) + 0x18)) = (s32) temp_a1_3;
                if (((*(s32 *)((u8 *)((*(void **)((u8 *)(arg0) + 0))) + 0x78)) < 0x29) && ((*(s8 *)((u8 *)(temp_s1_2) + 0x17)) == 4)) {
                    (*(s32 *)((u8 *)(arg0) + 0x18)) = (s32) (temp_a1_3 + *(s32 *)(((*(s32 *)((u8 *)((*(void **)((u8 *)(arg0) + 0))) + 0)) * 4) + &D_00166198));
                }
                (*(f32 *)((u8 *)(arg0) + 0x1C)) = (f32) ((f32) (*(s16 *)((u8 *)(temp_s1_2) + 0x2C)) * (*(f32 *)((u8 *)(temp_s2) + 0xC8)));
                var_v0_5 = (*(u8 *)((u8 *)(temp_s1_2) + 0x36));
                goto block_124;
            }
        }
    } else {
        temp_t0 = (*(s32 **)((u8 *)(temp_t2) + 0x120)) + (((*(s32 *)((u8 *)(temp_t2) + 0x74)) * 0x3C) + 0xDC);
        (*(s32 *)((u8 *)(arg0) + 0x20)) = (s32) (*(s8 *)((u8 *)(temp_t0) + 0x17));
        if (((*(s16 *)((u8 *)(temp_t0) + 0x12)) <= 0) || !((*(s32 *)((u8 *)(temp_t1) + 0x64)) & 0x800)) {
            temp_v1_10 = (*(s8 *)((u8 *)(temp_t0) + 0x17));
            switch (temp_v1_10) {                   
            default:                                
                var_f20 = (f32) (*(s16 *)((u8 *)(temp_t0) + 0x1A));
                break;
            case 5:                                 
                var_f20 = (((f32) (*(s16 *)((u8 *)(temp_t0) + 0x18)) + ((f32) (*(s16 *)((u8 *)(temp_t0) + 0x1A)) * *(s32 *)((((*(s32 *)((u8 *)(temp_s3) + 0xE4)) + 5) * 4) + &D_00167630))) - ((f32) (*(s32 *)((u8 *)(temp_s2) + 0x30)) * *(s32 *)((((*(s32 *)((u8 *)(temp_s2) + 0xE8)) + 5) * 4) + &D_00167630))) * ((f32) (0x64 - ((*(s8 *)((u8 *)(temp_t0) + 0x33)) * (*(s32 *)((u8 *)((temp_t1 + ((*(s8 *)((u8 *)(temp_t0) + 0x32)) * 4))) + 0x1A8)))) * 0.01f) * ((f32) (*(s16 *)((u8 *)(temp_t0) + 0x1C)) * 0.01f);
                break;
            case 6:                                 
                var_f20 = (((f32) (*(s16 *)((u8 *)(temp_t0) + 0x18)) + (f32) (*(s16 *)((u8 *)(temp_t0) + 0x1A))) - (f32) (*(s32 *)((u8 *)(temp_s2) + 0x28))) * ((f32) (0x64 - ((*(s8 *)((u8 *)(temp_t0) + 0x33)) * (*(s32 *)((u8 *)((temp_t1 + ((*(s8 *)((u8 *)(temp_t0) + 0x32)) * 4))) + 0x1A8)))) * 0.01f) * ((f32) (*(s16 *)((u8 *)(temp_t0) + 0x1C)) * 0.01f);
                break;
            case 4:                                 
                (*(s32 *)((u8 *)(arg0) + 0x40)) = 1;
                var_f20 = (f32) (*(s16 *)((u8 *)(temp_t0) + 0x1A));
                break;
            }
            if (((u8) (*(s8 *)((u8 *)(temp_t0) + 0x33)) << 0x18) > 0) {
                (*(s32 *)((u8 *)(arg0) + 0x3C)) = (s32) (*(s8 *)((u8 *)(temp_t0) + 0x32));
                temp_v0 = (*(s32 *)((u8 *)((temp_s2 + ((*(s8 *)((u8 *)(temp_t0) + 0x32)) * 4))) + 0x84));
                if (temp_v0 > 0) {
                    var_v0_7 = (*(s32 *)((u8 *)(arg0) + 0x20)) | 0x2000;
                    goto block_120;
                }
                if (temp_v0 < 0) {
                    var_v0_7 = (*(s32 *)((u8 *)(arg0) + 0x20)) | 0x1000;
block_120:
                    (*(s32 *)((u8 *)(arg0) + 0x20)) = var_v0_7;
                }
            }
            (*(s32 *)((u8 *)(arg0) + 0x24)) = (s32) (*(s8 *)((u8 *)(temp_t0) + 0x36));
            (*(s32 *)((u8 *)(arg0) + 0x28)) = (s32) (*(s8 *)((u8 *)(temp_t0) + 0x37));
            (*(s32 *)((u8 *)(arg0) + 0x2C)) = (s32) (*(s8 *)((u8 *)(temp_t0) + 0x38));
            (*(s32 *)((u8 *)(arg0) + 0x30)) = (s32) (*(s8 *)((u8 *)(temp_t0) + 0x39));
            (*(f32 *)((u8 *)(arg0) + 0x34)) = (f32) (*(s8 *)((u8 *)(temp_t0) + 0x35));
            (*(s32 *)((u8 *)(arg0) + 0x38)) = (s32) (*(s8 *)((u8 *)(temp_t0) + 0x34));
            if ((*(s8 *)((u8 *)(temp_t0) + 0x2B)) != 0) {
                (*(s32 *)((u8 *)(arg0) + 0x10)) = 0x42;
            }
            (*(s32 *)((u8 *)(arg0) + 0x14)) = (s32) (*(s16 *)((u8 *)(temp_t0) + 0x2C));
            (*(s32 *)((u8 *)(arg0) + 0x18)) = (s32) (*(s16 *)((u8 *)(temp_t0) + 0x2E));
            (*(f32 *)((u8 *)(arg0) + 0x1C)) = (f32) ((f32) (*(s16 *)((u8 *)(temp_t0) + 0x30)) * (*(f32 *)((u8 *)(temp_s2) + 0xC8)));
            var_v0_5 = (*(u8 *)((u8 *)(temp_t0) + 0x3A));
block_124:
            (*(s32 *)((u8 *)(arg0) + 0x44)) = (s32) var_v0_5;
        }
    }
    if ((*(s32 *)((u8 *)(arg0) + 0x40)) == 0) {
        if (btlActingUnit == 0xC) {
            var_f0_3 = (f32) (*(s32 (**)())syRandSlot)((s32 *)0xC);
            var_f2 = 0.2f;
            var_f3 = 0.9f;
        } else {
            var_f0_3 = (f32) (*(s32 (**)())syRandSlot)((s32 *)0xC);
            var_f2 = 0.1f;
            var_f3 = 0.95f;
        }
        var_f20 *= (var_f0_3 * 0.000030517578f * var_f2) + var_f3;
    }
    temp_v1_11 = (*(s32 *)((u8 *)(arg0) + 0x20));
    if (temp_v1_11 < 5) {

    } else if (temp_v1_11 == 8) {

    } else {
        temp_a1_4 = (*(void **)((u8 *)(arg0) + 4));
        temp_a0_9 = (*(s32 *)((u8 *)(temp_a1_4) + 0x60));
        if (temp_a0_9 & 4) {
            var_f20 *= 0.33333334f;
            (*(s32 *)((u8 *)(arg0) + 0x10)) = 0x43;
            (*(s32 *)((u8 *)(arg0) + 0x20)) = (s32) (temp_v1_11 | 0x400);
            (*(s32 *)((u8 *)(arg0) + 0x14)) = 0;
            (*(f32 *)((u8 *)(arg0) + 0x1C)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x1C)) * 0.33333334f);
            (*(f32 *)((u8 *)(arg0) + 0x34)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x34)) * 0.33333334f);
            (*(s32 *)((u8 *)(arg0) + 0x18)) = 0;
        } else if (temp_a0_9 & 1) {
            (*(s32 *)((u8 *)(arg0) + 0x20)) = (s32) (temp_v1_11 | 0x200);
            var_f20 *= 1.3f;
        }
        if (((*(s32 *)((u8 *)((*(void **)((u8 *)(arg0) + 0))) + 0)) < 4) && ((*(s32 *)((u8 *)(temp_a1_4) + 0)) < 4)) {
            var_f20 *= 0.33333334f;
        }
    }
    var_s1 = 1;
    if ((*(f32 *)((u8 *)(arg0) + 0x34)) <= 0.0f) {
        (*(s32 *)((u8 *)(arg0) + 0x38)) = 0;
    } else {
        (*(f32 *)((u8 *)(arg0) + 0x34)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x34)) * 0.01f);
loop_146:
        if (((*(s32 *)((u8 *)(arg0) + 0x38)) & var_s1) && ((*(f32 *)((u8 *)(arg0) + 0x34)) < ((f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f))) {
            (*(s32 *)((u8 *)(arg0) + 0x38)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x38)) & ~var_s1);
        }
        var_s1 *= 2;
        if (var_s1 < 0x100) {
            goto loop_146;
        }
    }
    if (var_f20 < 0.0f) {
        (*(s32 *)((u8 *)(arg0) + 0xC)) = 0;
        return;
    }
    (*(s32 *)((u8 *)(arg0) + 0xC)) = (s32) var_f20;
}
