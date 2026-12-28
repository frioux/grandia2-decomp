/* Parked: score 19304. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"
typedef struct U U;
struct U { s32 unk0; u8 p4[0x14]; struct U *unk18; u8 p1C[0x24]; s32 unk40; s32 unk44; s32 unk48; u8 p4C[0xC]; s32 unk58; u8 p5C[0x18]; s32 unk74; u8 p78[0x8]; s32 unk80; u8 p84[0x4]; s32 unk88; u8 end[0x254-0x8C]; };
s32 func_00159610(void *, s32, s32);                    
extern u8 D_00161B18[];
extern u8 D_00161B98[];
extern s32 D_00164EC8;

void func_00139648(s32 arg0, s32 arg1, s32 arg3) {
    s32 *var_a2_3;
    f32 (*temp_a1_4)();
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f12;
    f32 var_f20;
    s32 *temp_t3;
    s32 *var_a0;
    s32 *var_a2_2;
    s32 *var_s1;
    s32 *var_s1_2;
    s32 *var_s1_3;
    s32 *var_s1_4;
    s32 *var_t0;
    s32 temp_a0_2;
    s32 temp_a0_4;
    s32 temp_a0_8;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_t1;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 var_a0_2;
    s32 var_a3;
    s32 var_a3_2;
    s32 var_a3_3;
    s32 var_a3_4;
    s32 var_a3_5;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    U *temp_a0;
    U *temp_a0_3;
    U *temp_a0_5;
    U *temp_a0_6;
    U *temp_a0_7;
    U *temp_a1_3;
    U *temp_v0_2;
    U *temp_v0_5;
    U *temp_v0_6;
    U *temp_v1;
    U *temp_v1_2;
    U *temp_v1_3;
    U *temp_v1_4;
    U *temp_v1_5;
    U *temp_v1_6;
    U *var_a0_3;
    U *var_a2;

    var_a3 = arg3;
    switch (arg0) {
    case 1:
    case 2:
    case 11:
        var_a3 = 0;
    default:
block_20:
        temp_a0 = (*(U **)0x1703A0);
        temp_a0->unk74 = 0;
        var_a0 = temp_a0 + 0x44;
        var_a2 = (var_a3 * 0x254) + D_00161B18;
        if (var_a3 < 0) {
            var_a3_2 = 0 - var_a3;
            do {
                temp_v0 = var_a2->unk48;
                if (arg1 == 1) {
                    if (temp_v0 < 2) {

                    } else {
                        goto block_26;
                    }
                } else if (temp_v0 >= 0x40) {
block_26:
                    *var_a0 = var_a2->unk0;
                    var_a0 += 4;
                    temp_v1 = (*(U **)0x1703A0);
                    temp_v1->unk74 = (s32) (temp_v1->unk74 + 1);
                }
                var_a3_2 -= 1;
                var_a2 += 0x254;
            } while (var_a3_2 != 0);
        }
        temp_v1_2 = (*(U **)0x1703A0);
        var_a0_2 = 0;
        var_t0 = temp_v1_2 + 0x44;
        if ((temp_v1_2->unk74 - 1) > 0) {
            do {
                temp_t1 = var_a0_2 + 1;
                temp_t3 = var_t0 + 4;
                var_a3_3 = temp_t1;
                var_a2_2 = temp_t3;
                if (temp_t1 < ((*(U **)0x1703A0))->unk74) {
                    do {
                        temp_a1 = *var_t0;
                        temp_a0_2 = *var_a2_2;
                        if (*(f32 *)((temp_a0_2 * 0x254) + D_00161B98) < *(f32 *)((temp_a1 * 0x254) + D_00161B98)) {
                            *var_t0 = temp_a0_2;
                            *var_a2_2 = temp_a1;
                        }
                        var_a3_3 += 1;
                        var_a2_2 += 4;
                    } while (var_a3_3 < ((*(U **)0x1703A0))->unk74);
                }
                var_a0_2 = temp_t1;
                var_t0 = temp_t3;
            } while (var_a0_2 < (((*(U **)0x1703A0))->unk74 - 1));
        }
        temp_a0_3 = (*(U **)0x1703A0);
        var_s0 = temp_a0_3->unk74;
        if (arg1 == 1) {
            var_s1 = temp_a0_3 + 0x44;
            var_s0 = 0;
            if (var_s0 > 0) {
                temp_a0_4 = temp_a0_3->unk44;
                if ((temp_a0_4 != temp_a0_3->unk18->unk58) || (((U *)(D_00161B18 + (temp_a0_4 * 0x254)))->unk48 != 2)) {
loop_40:
                    var_s0 += 1;
                    var_s1 += 4;
                    if (var_s0 < ((*(U **)0x1703A0))->unk74) {
                        temp_a1_2 = *var_s1;
                        if ((temp_a1_2 == ((*(U **)0x1703A0))->unk18->unk58) && (((U *)(D_00161B18 + (temp_a1_2 * 0x254)))->unk48 == 2)) {
                            goto block_43;
                        }
                        goto loop_40;
                    }
                    goto block_44;
                }
block_43:
                if (var_s0 >= ((*(U **)0x1703A0))->unk74) {
                    goto block_44;
                }
                goto block_52;
            }
block_44:
            temp_v0_2 = (*(U **)0x1703A0);
            var_s0 = 0;
            temp_a2 = temp_v0_2->unk74;
            var_s1_2 = temp_v0_2 + 0x44;
            if (temp_a2 > 0) {
                temp_a0_5 = D_00161B18 + 0x48;
                if (*(s32 *)((temp_v0_2->unk44 * 0x254) + (u8 *)temp_a0_5) != 2) {
                    var_s0 = 1;
loop_47:
                    var_s1_2 += 4;
                    if (var_s0 < temp_a2) {
                        if (*(s32 *)((*var_s1_2 * 0x254) + (u8 *)temp_a0_5) != 2) {
                            var_s0 += 1;
                            goto loop_47;
                        }
                        goto block_51;
                    }
                    goto block_53;
                }
                goto block_51;
            }
            goto block_53;
        }
block_51:
        if (var_s0 < ((*(U **)0x1703A0))->unk74) {
block_52:
            ((*(U **)0x1703A0))->unk40 = var_s0;
        } else {
block_53:
            temp_a1_3 = (*(U **)0x1703A0);
            var_s0_2 = 0;
            temp_a2_2 = temp_a1_3->unk74;
            var_s1_3 = temp_a1_3 + 0x44;
            if (temp_a2_2 > 0) {
                if (temp_a1_3->unk44 != temp_a1_3->unk18->unk58) {
                    var_s0_2 = 1;
loop_56:
                    var_s1_3 += 4;
                    if (var_s0_2 < temp_a2_2) {
                        if (*var_s1_3 != temp_a1_3->unk18->unk58) {
                            var_s0_2 += 1;
                            goto loop_56;
                        }
                        goto block_61;
                    }
                    goto block_63;
                }
block_61:
                if (var_s0_2 < ((*(U **)0x1703A0))->unk74) {
                    ((*(U **)0x1703A0))->unk40 = var_s0_2;
                } else {
                    goto block_63;
                }
            } else {
block_63:
                temp_v1_3 = (*(U **)0x1703A0);
                var_f20 = 99999.9f;
                var_s0_3 = 0;
                var_s1_4 = temp_v1_3 + 0x44;
                if (temp_v1_3->unk74 > 0) {
                    do {
                        temp_v0_3 = *var_s1_4 * 0x254;
                        temp_a1_4 = *(f32 (**)())0x100A4C;
                        temp_a0_6 = ((*(U **)0x1703A0))->unk18;
                        temp_f12 = *(f32 *)(temp_v0_3 + D_00161B98 + 8) - temp_a0_6->unk88;
                        temp_f0 = *(f32 *)(temp_v0_3 + D_00161B98) - temp_a0_6->unk80;
                        temp_f0_2 = temp_a1_4(temp_a0_6, temp_a1_4, (temp_f0 * temp_f0) + (temp_f12 * temp_f12));
                        if (temp_f0_2 < var_f20) {
                            var_f20 = temp_f0_2;
                            ((*(U **)0x1703A0))->unk40 = var_s0_3;
                        }
                        var_s0_3 += 1;
                        var_s1_4 += 4;
                    } while (var_s0_3 < ((*(U **)0x1703A0))->unk74);
                }
            }
        }
        temp_v1_4 = (*(U **)0x1703A0);
        temp_v1_4->unk18->unk58 = (s32) (temp_v1_4 + (temp_v1_4->unk40 * 4))->unk44;
        return;
    case 4:
    case 5:
    case 7:
    case 9:
        var_a3 = 4;
        goto block_20;
    case 3:
        temp_a0_7 = (*(U **)0x1703A0);
        temp_a0_7->unk74 = 0xD;
        var_a2_3 = D_00161B18;
        temp_v1_5 = temp_a0_7->unk18;
        var_a3_4 = 0;
        temp_v1_5->unk58 = (s32) temp_v1_5->unk0;
        D_00164EC8 = 0;
        do {
            temp_v0_4 = ((U *)var_a2_3)->unk48;
            if (arg1 == 1) {
                if (temp_v0_4 < 2) {

                } else {
                    goto block_10;
                }
            } else if (temp_v0_4 >= 0x40) {
block_10:
                D_00164EC8 |= 1 << var_a3_4;
            }
            var_a3_4 += 1;
            var_a2_3 += 0x254;
        } while (var_a3_4 < 4);
        return;
    case 6:
    case 15:
        temp_v0_5 = (*(U **)0x1703A0);
        temp_v0_5->unk74 = 0xE;
        var_a3_5 = ((arg0 ^ 0xF) == 0) ? 0 : 4;
        ((*(U **)0x1703A0))->unk18->unk58 = func_00159610(temp_v0_5->unk18, 0, 0x1004);
        D_00164EC8 = 0;
        var_a0_3 = (var_a3_5 * 0x254) + D_00161B18;
        if (var_a3_5 < 0xC) {
            do {
                if (var_a0_3->unk48 >= 0x40) {
                    D_00164EC8 |= 1 << var_a3_5;
                }
                var_a3_5 += 1;
                var_a0_3 += 0x254;
            } while (var_a3_5 < 0xC);
            return;
        }
        break;
    case 8:
    case 10:
    case 12:
        temp_v0_6 = (*(U **)0x1703A0);
        temp_v0_6->unk74 = 1;
        temp_v0_6->unk40 = 0;
        temp_v1_6 = temp_v0_6->unk18;
        temp_a0_8 = temp_v1_6->unk0;
        temp_v1_6->unk58 = temp_a0_8;
        temp_v0_6->unk44 = temp_a0_8;
        return;
    }
}
