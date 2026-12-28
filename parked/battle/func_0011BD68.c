/* Parked: score 11085. m2c's draft made to compile; not worked over yet. */
#include "common.h"
#include "slots.h"

extern void SePlay(s32, void *);
extern s32 __divdf3(s32, s64);
extern s32 __extendsfdf2(f32);
extern s32 __fixdfsi(s32);
extern s32 __muldf3(s32, s64);
extern void func_00117848(s32, s32, s32, s32);
extern void func_0011A2C8(s32 *, s32);
extern void func_0011A370(s32 *, s32);
extern void func_00136A68(s32);
extern void func_00156CA8(s32 *, s32);
extern s32 func_00159610(s32 *, s32, s32);
extern s32 D_00108040;
extern s32 D_00161888;
extern s32 D_0016188C;
extern s32 btlUnits;
extern s32 D_00164AC8;
extern s32 D_00164ACC;
extern s32 D_00165640;
extern s32 btlActingUnit;
extern f32 btlAverageSpeed;
extern s32 D_00165678;
extern s32 D_00165738;
extern s32 D_00165C48;
extern s32 D_00165C50;
extern s32 D_00165DE8;
extern s32 D_00165E48;
extern s32 D_001661AC;
extern s64 D_00167690;
extern s32 gItems;
extern s32 gPartyMoves;

void func_0011BD68(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 *var_s0;
    s32 *var_s0_3;
    s32 *var_s1_2;
    s32 *var_s1_4;
    s32 *var_s1_5;
    s32 var_a1;
    s32 var_a1_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f3;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    s32 *var_s5;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v0_5;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 temp_v1_7;
    s32 var_s0_4;
    s32 var_s0_5;
    s32 var_s1;
    s32 var_s1_3;
    s32 var_s2;
    s32 var_s3;
    s32 var_v1;
    s32 var_v1_2;
    s8 temp_v1_4;
    s8 temp_v1_5;
    s8 var_v0;
    void *temp_a0_3;
    void *temp_a0_4;
    void *temp_s0;
    void *temp_v0_2;
    void *temp_v0_4;
    void *temp_v1_2;
    void *temp_v1_6;
    void *var_s0_2;

    temp_s0 = arg0 + 0x124;
    if (arg1 > 0) {
        temp_v1 = (*(s32 *)((u8 *)(arg0) + 0));
        if (temp_v1 < 4) {
            *((temp_v1 * 4) + &D_00165DE8) = 0x20;
        }
    }
    temp_v0 = (*(s32 *)((u8 *)(temp_s0) + 0x10)) - arg1;
    (*(s32 *)((u8 *)(temp_s0) + 0x10)) = temp_v0;
    if (temp_v0 <= 0) {
        if (D_00108040 & 0x400000) {
            (*(s32 *)((u8 *)(temp_s0) + 0x9C)) = 0;
            (*(s32 *)((u8 *)(temp_s0) + 0x10)) = (s32) (*(s32 *)((u8 *)(temp_s0) + 0xC));
            (*(s32 *)((u8 *)(temp_s0) + 0xF0)) = 0;
            (*(s32 *)((u8 *)(temp_s0) + 0xEC)) = 0;
            (*(s32 *)((u8 *)(temp_s0) + 0xE8)) = 0;
            (*(s32 *)((u8 *)(temp_s0) + 0xE4)) = 0;
            goto block_84;
        }
        (*(s32 *)((u8 *)(temp_s0) + 0x10)) = 0;
        (*(s32 *)((u8 *)(temp_s0) + 0x9C)) = 0x80;
        (*(s32 *)((u8 *)(temp_s0) + 0xF0)) = 0;
        (*(s32 *)((u8 *)(temp_s0) + 0xEC)) = 0;
        (*(s32 *)((u8 *)(temp_s0) + 0xE8)) = 0;
        (*(s32 *)((u8 *)(temp_s0) + 0xE4)) = 0;
        (*(s32 *)((u8 *)(arg0) + 0x60)) = 0;
        temp_a1 = (*(s32 *)((u8 *)(arg0) + 4));
        if ((temp_a1 != 0) && ((*(s32 *)((u8 *)((&btlUnits + (temp_a1 * 0x254))) + 0x48)) < 0x40)) {
            if (btlActingUnit == temp_a1) {
                (*(s32 *)((u8 *)(arg0) + 0x60)) = 8;
            }
        } else if (btlActingUnit == 0xC) {
            func_0011A370(arg0, temp_a1);
        } else if (D_00165C48 < 0) {
            D_00165C48 = (*(s32 *)((u8 *)(arg0) + 0));
        }
        func_0011A2C8(arg0, 2);
        (*(s32 *)((u8 *)(arg0) + 0xDC)) = 0x80;
        (*(s32 *)((u8 *)(arg0) + 0xE0)) = 1;
        func_00136A68((*(s32 *)((u8 *)(arg0) + 0)));
        (*(s32 *)((u8 *)(arg0) + 0xC0)) = 0;
        *(((*(s32 *)((u8 *)(arg0) + 0)) * 4) + &D_00165C50) = 0;
        (*(f32 *)((u8 *)(arg0) + 0xC8)) = 1.0f;
        if ((*(s32 *)((u8 *)(arg0) + 0)) < 4) {
            temp_v0_2 = (*(void **)((u8 *)(arg0) + 0x120));
            temp_v1_2 = (*(void **)((u8 *)(temp_v0_2) + 0x5C));
            temp_a0 = (*(s32 *)((u8 *)(temp_v0_2) + 0x94));
            temp_v0_3 = (*(s32 *)((u8 *)(temp_v1_2) + 4));
            (*(s32 *)((u8 *)(arg0) + 0x30)) = temp_a0;
            (*(f32 *)((u8 *)(arg0) + 0x38)) = 0.0f;
            (*(void **)((u8 *)(arg0) + 0x28)) = temp_v1_2;
            (*(s32 *)((u8 *)(arg0) + 0x34)) = temp_a0;
            (*(f32 *)((u8 *)(arg0) + 0x40)) = 0.0f;
            if (temp_v0_3 >= 0) {
                var_f1 = (f32) temp_v0_3;
            } else {
                var_f1 = 2.0f * (f32) ((temp_v0_3 & 1) | ((u32) temp_v0_3 >> 1));
            }
            temp_f0 = var_f1 - 1.0f;
            temp_v1_3 = D_00164AC8 - 1;
            (*(f32 *)((u8 *)(arg0) + 0x38)) = 3.0f;
            (*(f32 *)((u8 *)(arg0) + 0x3C)) = 0.5f;
            D_00165678 = 2;
            (*(f32 *)((u8 *)(arg0) + 0x40)) = temp_f0;
            D_00164AC8 = temp_v1_3;
            (*(f32 *)((u8 *)(arg0) + 0x44)) = temp_f0;
            (*(s32 *)((u8 *)(arg0) + 0x34)) = 0;
            (*(s32 *)((u8 *)(arg0) + 0x84)) = 0;
            if (temp_v1_3 > 0) {
                var_s1 = 0;
                var_s0 = &btlUnits;
                do {
                    temp_a0_2 = (*(s32 *)((u8 *)(var_s0) + 0x48));
                    if ((temp_a0_2 >= 0x40) && ((*(s32 *)((u8 *)(var_s0) + 0x58)) == (*(s32 *)((u8 *)(arg0) + 0)))) {
                        if (var_s1 < 4) {
                            var_v1 = temp_a0_2;
                            if (temp_a0_2 < 0x80) {
                                var_v1 = (*(s32 *)((u8 *)(var_s0) + 0xDC));
                            }
                            if (var_v1 == 0xA3) {
                                temp_a0_3 = gItems + (*(s32 *)((u8 *)((((*(s32 *)((u8 *)(var_s0) + 0x78)) * 0x50) + gItems)) + 0x48));
                                temp_v1_4 = (*(s8 *)((u8 *)(temp_a0_3) + 0));
                                if (temp_v1_4 < 5) {
                                    var_v0 = (*(s8 *)((u8 *)(temp_a0_3) + 0x16));
                                    goto block_35;
                                }
                                if (temp_v1_4 == 8) {
                                    var_v0 = (*(s8 *)((u8 *)(temp_a0_3) + 0x16));
                                    goto block_35;
                                }
                                goto block_36;
                            }
                            if (var_v1 == 0xA0) {
                                temp_a0_4 = gPartyMoves + ((*(s32 *)((u8 *)(var_s0) + 0x78)) * 0x6C);
                                temp_v1_5 = (*(s8 *)((u8 *)(temp_a0_4) + 0x16));
                                if ((temp_v1_5 < 5) || (temp_v1_5 == 8)) {
                                    var_v0 = (s8) (*(u8 *)((u8 *)(temp_a0_4) + 0x30));
block_35:
                                    if (!(var_v0 & 0x80)) {
                                        goto block_36;
                                    }
                                } else {
block_36:
                                    goto block_37;
                                }
                            } else {
block_37:
                                var_a1 = 1;
                                goto block_39;
                            }
                        } else {
                            var_a1 = 0;
block_39:
                            (*(s32 *)((u8 *)(var_s0) + 0x58)) = func_00159610(var_s0, var_a1, 0x1004);
                        }
                    }
                    var_s1 += 1;
                    var_s0 += 149;
                } while (var_s1 < 0xC);
            }
        } else {
            var_s3 = 7;
            var_s0_2 = &btlUnits + 0x954;
            var_s1_2 = &btlUnits + 0x950;
            do {
                if (((*(s32 *)((u8 *)(var_s0_2) + 0x44)) >= 0x40) && ((*(s32 *)((u8 *)(var_s0_2) + 0)) == (*(s32 *)((u8 *)(arg0) + 0)))) {
                    func_0011BD68(var_s1_2, 0x98967F, 0, 0);
                }
                var_s1_2 += 149;
                var_s3 -= 1;
                var_s0_2 += 0x254;
            } while (var_s3 >= 0);
            temp_v0_4 = (*(void **)((u8 *)(arg0) + 0x120));
            temp_v1_6 = (*(void **)((u8 *)(temp_v0_4) + 0x38));
            temp_a0_5 = (*(s32 *)((u8 *)(temp_v0_4) + 0x60));
            (*(void **)((u8 *)(arg0) + 0x28)) = temp_v1_6;
            temp_a1_2 = (*(s32 *)((u8 *)(temp_v1_6) + 4));
            (*(s32 *)((u8 *)(arg0) + 0x30)) = temp_a0_5;
            (*(f32 *)((u8 *)(arg0) + 0x38)) = 0.0f;
            (*(s32 *)((u8 *)(arg0) + 0x2C)) = (s32) (*(s32 *)((u8 *)(temp_v0_4) + 0x4C));
            (*(s32 *)((u8 *)(arg0) + 0x34)) = temp_a0_5;
            (*(f32 *)((u8 *)(arg0) + 0x40)) = 0.0f;
            if (temp_a1_2 >= 0) {
                var_f1_2 = (f32) temp_a1_2;
            } else {
                var_f1_2 = 2.0f * (f32) ((temp_a1_2 & 1) | ((u32) temp_a1_2 >> 1));
            }
            temp_f0_2 = var_f1_2 - 1.0f;
            (*(s32 *)((u8 *)(arg0) + 0x34)) = 0;
            temp_v0_5 = D_00164ACC - 1;
            (*(s32 *)((u8 *)(arg0) + 0x84)) = 0;
            D_00164ACC = temp_v0_5;
            (*(f32 *)((u8 *)(arg0) + 0x40)) = temp_f0_2;
            (*(f32 *)((u8 *)(arg0) + 0x44)) = temp_f0_2;
            if (temp_v0_5 > 0) {
                var_s0_3 = &btlUnits;
                var_s1_3 = 0;
                do {
                    if (((*(s32 *)((u8 *)(var_s0_3) + 0x48)) >= 0x40) && ((*(s32 *)((u8 *)(var_s0_3) + 0x58)) == (*(s32 *)((u8 *)(arg0) + 0)))) {
                        if (var_s1_3 < 4) {
                            var_a1_2 = 0;
                        } else {
                            var_a1_2 = 1;
                        }
                        (*(s32 *)((u8 *)(var_s0_3) + 0x58)) = func_00159610(var_s0_3, var_a1_2, 0x1004);
                    }
                    var_s1_3 += 1;
                    var_s0_3 += 149;
                } while (var_s1_3 < 0xC);
            } else {
                var_s1_4 = &btlUnits;
                temp_a0_6 = (*(s32 *)((u8 *)(arg0) + 0x5C));
                D_001661AC = (__fixdfsi(__divdf3(__muldf3(__extendsfdf2((*(f32 (**)(s32, s32, f32, f32))atan2fSlot)(temp_a0_5, temp_a1_2, (*(f32 *)((u8 *)(&D_00165738) + 0xC)), (*(f32 *)((u8 *)(&D_00165738) + 0x14)))), 0x81E0 << 0x2F), D_00167690)) - 0x8000) & 0xFFFF;
                if ((*(s32 *)((u8 *)((&btlUnits + (temp_a0_6 * 0x254))) + 0x48)) < 0x40) {
                    var_s0_4 = 0;
                    if ((*(s32 *)((u8 *)(&btlUnits) + 0x48)) < 0x40) {
                        var_s5 = (s32 *)0x160000;
                        var_s0_4 = 1;
loop_66:
                        var_s1_4 += 149;
                        if (var_s0_4 < 4) {
                            if ((*(s32 *)((u8 *)(var_s1_4) + 0x48)) < 0x40) {
                                var_s0_4 += 1;
                                goto loop_66;
                            }
                        }
                    } else {
                        var_s5 = &D_00165640;
                    }
                    var_s2 = var_s0_4;
                } else {
                    var_s2 = temp_a0_6;
                    var_s5 = &D_00165640;
                }
                var_s1_5 = &btlUnits;
                var_s0_5 = 0;
                do {
                    temp_v1_7 = (*(s32 *)((u8 *)(var_s1_5) + 0x48));
                    if (temp_v1_7 >= 0x40) {
                        (*(s32 *)((u8 *)(var_s1_5) + 0xCC)) = 0;
                        (*(s32 *)((u8 *)(var_s1_5) + 0x1C0)) = (s32) ((*(s32 *)((u8 *)(var_s1_5) + 0x1C0)) & ~6);
                        if (var_s0_5 != var_s2) {
                            if (temp_v1_7 < 0x80) {
                                (*(s32 *)((u8 *)(var_s1_5) + 0xDC)) = 0x82;
                                (*(s32 *)((u8 *)(var_s1_5) + 0xE0)) = 0;
                            } else {
                                (*(s32 *)((u8 *)(var_s1_5) + 0x34)) = 0;
                                (*(s32 *)((u8 *)(var_s1_5) + 0x30)) = 0;
                                func_0011A2C8(var_s1_5, 0x82);
                            }
                            (*(s32 *)((u8 *)(var_s1_5) + 0x58)) = var_s2;
                        }
                    }
                    var_s0_5 += 1;
                    var_s1_5 += 149;
                } while (var_s0_5 < 4);
                *var_s5 = 0x81;
            }
        }
    } else {
block_84:
        if (arg3 > 0) {
            SePlay(0x14, arg0 + 0x80);
            (*(s32 *)((u8 *)(arg0) + 0xDC)) = 0x80;
            (*(s32 *)((u8 *)(arg0) + 0xE0)) = 1;
            (*(s32 *)((u8 *)(arg0) + 0xC0)) = 0;
            (*(f32 *)((u8 *)(arg0) + 0xC8)) = (f32) ((f32) arg3 * 0.0001f);
            (*(f32 *)((u8 *)(arg0) + 0xCC)) = (f32) (((f32) (*(s32 *)((u8 *)(arg0) + 0x158)) / btlAverageSpeed) / (((f32) D_00164AC8 * 60.0f) + 240.0f));
            if (((*(s32 *)((u8 *)(arg0) + 0)) >= 4) && ((*(s32 *)((u8 *)(arg0) + 0x74)) >= 5)) {
                func_00156CA8(arg0, 1);
            }
            func_00117848(1, 0xC0FFFFFF, 0xFFFFFF, 0x10);
            if (btlActingUnit == 0xC) {
                D_00161888 = 2;
                D_0016188C = 0x30;
            }
        } else if ((arg2 > 0) && ((*(f32 *)((u8 *)(arg0) + 0xC8)) > 0.0f)) {
            SePlay(0x13, arg0 + 0x80);
            if ((*(s32 *)((u8 *)(arg0) + 0xC0)) < 2) {
                var_f0 = (f32) arg2;
                var_f1_3 = 0.0001f;
            } else {
                var_f0 = (f32) arg2;
                var_f1_3 = 0.0002f;
            }
            temp_f3 = (*(f32 *)((u8 *)(arg0) + 0xD4));
            (*(f32 *)((u8 *)(arg0) + 0xD0)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0xD0)) + (var_f0 * var_f1_3 * temp_f3 * *(((*(s32 *)((u8 *)(arg0) + 0)) * 4) + &D_00165E48)));
            temp_f0_3 = temp_f3 - 0.25f;
            (*(f32 *)((u8 *)(arg0) + 0xD4)) = temp_f0_3;
            if (temp_f0_3 < 0.25f) {
                (*(f32 *)((u8 *)(arg0) + 0xD4)) = 0.25f;
            }
        }
        if (!((*(s32 *)((u8 *)(arg0) + 0x64)) & 0x400)) {
            if ((*(s32 *)((u8 *)(arg0) + 0x48)) != 0x42) {
                var_v1_2 = (*(s32 *)((u8 *)(temp_s0) + 0xCC));
            } else {
                var_v1_2 = (*(s32 *)((u8 *)(temp_s0) + 0xD0));
            }
            if ((*(s32 *)((u8 *)(arg0) + 0xD8)) < var_v1_2) {
                (*(s32 *)((u8 *)(arg0) + 0xD8)) = var_v1_2;
            }
        }
        if ((D_00165678 == 0) && ((*(s32 *)((u8 *)(arg0) + 0)) < 4)) {
            D_00165678 = 1;
        }
    }
}
