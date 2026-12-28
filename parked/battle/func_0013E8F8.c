/* Parked: score 17006. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"
typedef struct U U;
struct U { s32 unk0; u8 p4[0xC]; struct U *unk10; s32 unk14; u8 p18[0x30]; s32 unk48; u8 p4C[0x18]; s32 unk64; u8 p68[0xB8]; s32 unk120; u8 p124[0x18]; s32 unk13C; u8 p140[0x4]; s32 unk144; u8 p148[0x2C]; s32 unk174; u8 p178[0x48]; s32 unk1C0; u8 end[0x254-0x1C4]; };
extern s32 D_00161AF4;
extern s32 D_00161AFC;
extern u8 D_00164F74[];
extern u8 D_00166028[];
extern u8 D_00166058[];
extern s32 gItems;
extern f32 (*gPartyMoves)(s32 *, s32, s32, s32, f32);
extern s32 gSpecialBattle;

void func_0013E8F8(s32 arg3) {
    f32 (*temp_a1_2)(s32 *, s32, f32 (*)(s32 *, s32, s32, s32, f32), f32 (*)(s32 *, s32, s32, s32, f32), f32);
    f32 (*temp_a2_2)(s32 *, s32, f32 (*)(s32 *, s32, s32, s32, f32), f32 (*)(s32 *, s32, s32, s32, f32), f32);
    s32 *temp_a0;
    s32 *temp_s4;
    s32 *temp_t0;
    s32 *var_a1;
    s32 *var_a1_2;
    s32 *var_a2;
    s32 *var_a2_3;
    s32 *var_a3_2;
    s32 *var_a3_3;
    s32 *var_s0_2;
    s32 *var_s1;
    s32 *var_s2;
    s32 *var_t0_2;
    s32 *var_v0;
    s32 *var_v1_2;
    s32 *var_v1_3;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 var_a3;
    s32 var_s5;
    s32 var_s5_2;
    s32 var_s6;
    s32 var_t0;
    s32 var_v0_2;
    s32 var_v1;
    s8 *var_a2_2;
    s8 *var_t1;
    s8 temp_v1_2;
    s8 temp_v1_3;
    U *temp_s0;
    U *temp_s0_2;
    U *temp_s3;
    U *var_s0;
    U *var_s1_2;

    var_a3 = arg3;
    var_v1 = 0xC8;
    temp_s3 = (*(U **)0x1703C0);
    temp_s4 = temp_s3 + 0x4A0;
    var_v0 = temp_s4;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 += 4;
    } while (var_v1 > 0);
    if (*(s32 *)0x1703C8 == 0) {
        temp_v1 = *(s32 *)0x170004;
        if (temp_v1 == 4) {
            var_a1 = temp_s4;
            var_a3_2 = temp_s3 + 0x180;
            var_a2 = temp_s3->unk10 + 0x160;
            var_t0 = 5;
            do {
                temp_v0 = *var_a2;
                if (temp_v0 > 0) {
                    *var_a3_2 = temp_v0;
                    *var_a1 = 1;
                    var_a3_2 += 4;
                    if (((U *)((*var_a2 * 0x50) + (u8 *)gItems))->unk48 == 0xFFFFFFFF) {
                        *var_a1 = 0x101;
                    }
                    var_a1 += 4;
                }
                var_t0 -= 1;
                var_a2 += 4;
            } while (var_t0 >= 0);
        } else if (temp_v1 < 2) {
            switch (temp_v1) {                      /* switch 1; irregular */
            case 0:                                 /* switch 1 */
                var_a3 = 0x65;
                break;
            case 1:                                 /* switch 1 */
                var_a3 = 0xC9;
                break;
            }
            var_a2_2 = var_a3 + D_00164F74;
            if (0 >= var_a3) {
                var_a1_2 = temp_s3 + 0x180;
                var_v1_2 = (0 * 4) + temp_s4;
                do {
                    if (*var_a2_2 > 0) {
                        *var_a1_2 = var_a3;
                        *var_v1_2 = 1;
                        var_a1_2 += 4;
                        var_v1_2 += 4;
                    }
                    var_a3 += 1;
                    var_a2_2 += 1;
                } while (0 >= var_a3);
            }
        } else {
            switch (temp_v1) {                      /* switch 2; irregular */
            case 2:                                 /* switch 2 */
                break;
            case 3:                                 /* switch 2 */
                break;
            }
            var_t1 = 0 + D_00164F74;
            if (0 >= 0) {
                var_t0_2 = (0 * 4) + temp_s4;
                var_a3_3 = temp_s3 + 0x180;
                var_a2_3 = (0 * 0x50) + 0x44 + gItems;
                do {
                    if ((*var_t1 > 0) && (((s32) *(s32 *)((u8 *)gItems + *var_a2_3) >> (((U *)temp_s3->unk10)->unk120 - 1)) & 1)) {
                        *var_a3_3 = 0;
                        *var_t0_2 = 1;
                        var_a3_3 += 4;
                        var_t0_2 += 4;
                    }
                    var_a2_3 += 0x50;
                    var_t1 += 1;
                } while (0 >= (0 + 1));
            }
        }
    } else {
        temp_a2 = *(s32 *)0x170004;
        var_s6 = 0;
        if (temp_a2 != 0) {
            if (temp_a2 >= 0) {
                if (temp_a2 < 4) {
                    temp_a1 = temp_s3->unk10->unk174;
                    if (temp_a1 >= 0x2BC) {
                        var_s1 = temp_s3 + 0x180;
                        var_s5 = 0;
                        temp_s0 = D_00161AF4 + ((temp_a1 * 0x48) + 0xFFFF3B20);
                        temp_s0_2 = ((temp_a2 ^ 2) == 0) ? (temp_s0 + 0x18) : temp_s0;
                        var_s0 = ((temp_a2 ^ 3) == 0) ? (temp_s0_2 + 0x30) : temp_s0_2;
                        do {
                            temp_v1_2 = var_s0->unk0;
                            if (temp_v1_2 > 0) {
                                if (var_s0->unk0 > 0) {
                                    *var_s1 = (s32) temp_v1_2;
                                    temp_s2 = var_s6 * 4;
                                    *(s32 *)((u8 *)temp_s4 + temp_s2) = (s32) var_s0->unk0;
                                    var_s1 += 4;
                                    temp_a1_2 = *(f32 (**)(s32 *, s32, f32 (*)(s32 *, s32, s32, s32, f32), f32 (*)(s32 *, s32, s32, s32, f32), f32))0x10193C;
                                    temp_a0 = temp_s3->unk10;
                                    if (((U *)temp_a0)->unk13C >= (s32) temp_a1_2(D_00166058, temp_a1_2, (f32 (*)(s32 *, s32, s32, s32, f32))0x6C, gPartyMoves, ((f32) ((U *)((var_s0->unk0 * 0x6C) + (u8 *)gPartyMoves))->unk14 * *((((U *)temp_s3->unk10)->unk0 * 4) + D_00166058)) + 0.001f)) {
                                        var_v1_3 = temp_s4 + temp_s2;
                                        if (!(((U *)temp_a0)->unk1C0 & 0x20)) {
                                            if (((U *)temp_a0)->unk64 & 0x800) {
                                                goto block_62;
                                            }
                                        } else {
                                            goto block_63;
                                        }
                                    } else {
block_62:
                                        var_v1_3 = temp_s4 + temp_s2;
block_63:
                                        *var_v1_3 += 0x100;
                                    }
                                } else {
                                    *var_s1 = 0;
                                    *(temp_s4 + (var_s6 * 4)) = 0x100;
                                    var_s1 += 4;
                                }
                                var_s6 += 1;
                            }
                            var_s5 += 1;
                            var_s0 += 4;
                        } while (var_s5 < 6);
                    }
                }
            }
        } else {
            var_s2 = temp_s3 + 0x180;
            var_s1_2 = D_00161AFC + (((U *)temp_s3->unk10)->unk120 * 0x18);
            if ((u32) (gSpecialBattle - 0x65) < 5U) {
                temp_v0_2 = gSpecialBattle * 0x18;
                if (gSpecialBattle < 0x68) {
                    var_v0_2 = temp_v0_2 - 0x8B8;
                } else {
                    var_v0_2 = temp_v0_2 - 0x8A0;
                }
                var_s1_2 = D_00161AFC + var_v0_2;
            }
            var_s0_2 = (0 * 4) + temp_s4;
            var_s5_2 = 5;
            do {
                temp_v1_3 = var_s1_2->unk0;
                if (temp_v1_3 > 0) {
                    if (var_s1_2->unk0 > 0) {
                        *var_s2 = (s32) temp_v1_3;
                        var_s2 += 4;
                        *var_s0_2 = (s32) var_s1_2->unk0;
                        temp_a2_2 = (*(U **)0x10193C);
                        temp_t0 = temp_s3->unk10;
                        if ((((U *)temp_t0)->unk144 < (s32) 0)) {
                            *var_s0_2 += 0x100;
                        }
                    } else {
                        *var_s2 = 0;
                        *var_s0_2 = 0x100;
                        var_s2 += 4;
                    }
                    var_s0_2 += 4;
                }
                var_s5_2 -= 1;
                var_s1_2 += 4;
            } while (var_s5_2 >= 0);
        }
    }
}
