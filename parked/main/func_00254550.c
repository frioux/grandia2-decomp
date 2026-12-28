/* score 18913: a compiling draft from the disc's code, not yet worked on. */
#include "common.h"

/* A compiling draft: a starting point, not a match. */
#define M2C_UNK s32
#define M2C_UNK8 u8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(e, t, o) (*(t)((s8 *)(e) + (o)))
#define M2C_ERROR(x) 0
#define M2C_BITWISE(t, e) ((t)(e))

M2C_UNK func_00254C20(s32, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00254C58(s32, M2C_UNK, s32, s32);      /* extern */
M2C_UNK sceMcClose(s32, u32, s32);                  /* extern */
s32 sceMcGetInfo(s32, M2C_UNK, void *, s32 *);      /* extern */
extern s32 D_002E6528;
extern s32 D_002E652C;
extern M2C_UNK D_002E6530;
extern M2C_UNK D_002E666C;
extern s32 D_002E6670;

s32 func_00254550(s32 *arg1, u32 arg2, s32 arg3) {
    M2C_UNK var_a1_2;
    M2C_UNK var_a2_2;
    M2C_UNK var_a2_3;
    M2C_UNK var_a2_4;
    M2C_UNK var_v1;
    s32 *temp_a3_2;
    s32 *var_a1;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a3;
    s32 temp_a3_3;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 var_a0;
    s32 var_a2_5;
    s32 var_a2_6;
    s32 var_a3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    u32 var_a2;
    void *temp_t1;
    void *temp_v0;

    var_a1 = arg1;
    var_a2 = arg2;
    if (var_a1 == (s32 *)-1) {
        var_v0_2 = M2C_FIELD(&D_002E666C, s32 *, 0) - 1;
        if (M2C_FIELD(&D_002E666C, s32 *, 0) <= 0) {
            temp_v0 = (D_002E6528 << 5) + &D_002E6530;
            M2C_FIELD(temp_v0, s32 *, 0x18) = (s32) M2C_FIELD(temp_v0, s32 *, 0xC);
            if (sceMcGetInfo(D_002E6528, 0, temp_v0 + 0xC, NULL) == 0) {
                var_v0_2 = 8;
                goto block_4;
            }
        } else {
block_4:
            M2C_FIELD(&D_002E666C, s32 *, 0) = var_v0_2;
        }
        D_002E6670 = 0;
        goto block_112;
    }
    if (var_a1 == (s32 *)1) {
        var_a2 -= 1;
        D_002E6670 = 0;
        M2C_FIELD(&D_002E666C, s32 *, 0) = 8;
        switch (var_a2) {                           /* switch 1 */
        case 4:                                     /* switch 1 */
            if (arg3 >= 0) {
                var_v0 = 0;
                if (arg3 == *(s32 *)0x40A28C) {
                    goto block_79;
                }
                /* Duplicate return node #113. Try simplifying control flow for better match */
                return var_v0;
            }
            switch (arg3) {                         /* switch 2; irregular */
            case -2:                                /* switch 2 */
                var_a2_2 = -0xFD;
                break;
            case -3:                                /* switch 2 */
                var_a2_2 = -0xBF;
                break;
            case -4:                                /* switch 2 */
                var_a2_2 = -0xF9;
                break;
            default:                                /* switch 2 */
                var_a2_2 = ((arg3 ^ -5) == 0) ? -0xF5 : -0xFF;
                break;
            }
        ; /* m2c: not converted */
            goto block_112;
        case 5:                                     /* switch 1 */
            switch (arg3) {                         /* switch 3; irregular */
            default:                                /* switch 3 */
                temp_a3 = *(s32 *)0x40A28C;
                if (arg3 == temp_a3) {
                    sceMcClose(*(s32 *)0x40A288, var_a2, temp_a3);
                }
        ; /* m2c: not converted */
                goto block_25;
            }
            break;
        case 0:                                     /* switch 1 */
            temp_t1 = (D_002E6528 << 5) + &D_002E6530;
            if (arg3 >= -2) {
                if (arg3 < 0) {
                    if (M2C_FIELD(temp_t1, s32 *, 0xC) == 2) {
                        sceMcGetInfo(D_002E6528, 0, temp_t1 + 0xC, temp_t1 + 0x10);
                        D_002E652C = D_002E6528;
                        D_002E6528 -= 1;
                    }
                } else if (arg3 == 0) {
                    if (D_002E652C < 0) {
                        if ((M2C_FIELD(temp_t1, s32 *, 0x18) == 0) && (M2C_FIELD(temp_t1, s32 *, 0xC) == 2)) {
                            sceMcGetInfo(D_002E6528, 0, temp_t1 + 0xC, temp_t1 + 0x10);
                            D_002E652C = D_002E6528;
                            D_002E6528 -= 1;
                        }
                    } else {
                        if (M2C_FIELD(temp_t1, s32 *, 0x14) != 0) {
                            if (M2C_FIELD(temp_t1, s32 *, 0xC) == 2) {
                                func_00254C20(D_002E652C, 0x12, 0x41, 0);
                                func_00254C20(D_002E652C, 1, 0, 0);
                            }
                        } else if (M2C_FIELD(temp_t1, s32 *, 0xC) == 2) {
                            func_00254C20(D_002E652C, 0x12, 0x41, 0);
                            func_00254C20(D_002E652C, 1, -0xFD, 0);
                        }
                        D_002E652C = -1;
                    }
                } else {
                    goto block_51;
                }
            } else {
block_51:
                if ((M2C_FIELD(temp_t1, s32 *, 0x18) == 2) && (M2C_FIELD(temp_t1, s32 *, 0xC) == 0)) {
                    M2C_FIELD(temp_t1, s32 *, 0x14) = 0;
                    M2C_FIELD(temp_t1, s32 *, 0xC) = 0;
                    M2C_FIELD(temp_t1, s32 *, 0x10) = 0;
                    func_00254C20(D_002E6528, 2, 0, 0);
                }
            }
            temp_v0_2 = D_002E6528 + 1;
            D_002E6528 = temp_v0_2;
            if (temp_v0_2 >= 2) {
                D_002E6528 = 0;
            }
            goto block_112;
        case 15:                                    /* switch 1 */
            if (arg3 < 0) {
                func_00254C20(*(s32 *)0x40A290, 3, -0xFF, 0);
            } else {
                temp_a1 = *(s32 *)0x40A290;
                temp_v0_3 = temp_a1 << 5;
                temp_a3_2 = temp_v0_3 + (&D_002E6530 + 0x10);
                *(temp_v0_3 + (&D_002E6530 + 0x14)) = 1;
                *temp_a3_2 = 0x1F40;
                D_002E6528 = temp_a1;
                if (sceMcGetInfo(temp_a1, 0, temp_v0_3 + (&D_002E6530 + 0xC), temp_a3_2) == 0) {
                    M2C_FIELD(&D_002E666C, s32 *, 0x666C) = 8;
                }
                func_00254C58(D_002E6528, 3, 0x64, 0x64);
                func_00254C20(D_002E6528, 3, 0, 0);
            }
            goto block_112;
        case 2:                                     /* switch 1 */
            var_v0 = 0;
            if (arg3 < 0) {
                if (arg3 != -2) {
                    var_v0_3 = arg3 ^ -4;
                    var_v1 = -0xF9;
                    var_a2_3 = (var_v0_3 == 0) ? var_v1 : -0xFF;
                } else {
                    goto block_97;
                }
                goto block_106;
            }
            /* Duplicate return node #113. Try simplifying control flow for better match */
            return var_v0;
        }
    } else {
        var_v0 = 0;
        if (var_a1 == NULL) {
            var_a1 = &D_002E6670;
            temp_a0 = D_002E6670 + 1;
            D_002E6670 = temp_a0;
            if (var_a2 != 5) {
                if ((s32) var_a2 < 6) {
                    if (var_a2 != 3) {
                        return 0;
                    }
                    var_v0 = -1;
                    if (arg3 < 0) {
                        if (arg3 == -2) {
                            var_a2_4 = -0xFD;
                        } else {
                            var_a2_4 = ((arg3 ^ -4) == 0) ? -0xF9 : -0xFF;
                        }
        ; /* m2c: not converted */
                        return -1;
                    }
                    /* Duplicate return node #113. Try simplifying control flow for better match */
                    return var_v0;
                }
                if (var_a2 != 6) {
                    var_v0 = 0;
                    if (var_a2 == 0x10) {
                        if (temp_a0 >= 0x186) {
                            D_002E6670 = 0x186;
                        }
                        var_a2_5 = D_002E6670;
                        var_a0 = *(s32 *)0x40A290;
                        var_a1_2 = 3;
                        var_a3 = 0x186;
                        goto block_93;
                    }
                    /* Duplicate return node #113. Try simplifying control flow for better match */
                    return var_v0;
                }
                switch (arg3) {                     /* switch 5; irregular */
                default:                            /* switch 5 */
                    temp_a3_3 = *(s32 *)0x40A28C;
                    if (arg3 != temp_a3_3) {
                        func_00254C58(*(s32 *)0x40A290, 0xC, *(s32 *)0x40A294, temp_a3_3);
                        temp_a1_2 = *(s32 *)0x40A28C;
                        temp_v0_4 = *(s32 *)0x40A294 + (temp_a1_2 / 14);
                        *(s32 *)0x40A294 = temp_v0_4;
                        if (temp_a1_2 < temp_v0_4) {
                            *(s32 *)0x40A294 = temp_a1_2;
                        }
block_25:
                        return -1;
                    }
                    sceMcClose(*(s32 *)0x40A288, (u32) &D_002E6670, temp_a3_3);
                    var_a3 = *(s32 *)0x40A28C;
                    var_a0 = *(s32 *)0x40A290;
                    var_a2_5 = arg3;
                    var_a1_2 = 0xC;
block_93:
                    func_00254C58(var_a0, var_a1_2, var_a2_5, var_a3);
                    return -1;
                case -2:                            /* switch 5 */
        return 0;
block_97:
                    var_a2_3 = -0xFD;
block_106:
        ; /* m2c: not converted */
                    goto block_112;
        return 0;
        return 0;
                    var_a2_3 = -0xFC;
                    goto block_106;
                case -4:                            /* switch 5 */
        return 0;
                    var_a2_3 = -0xF9;
                    goto block_106;
        return 0;
        return 0;
                    var_a2_3 = -0xF5;
                    goto block_106;
                }
            } else {
                if (arg3 >= 0) {
                    var_v0 = -1;
                    if (arg3 == *(s32 *)0x40A28C) {
block_79:
                        sceMcClose(*(s32 *)0x40A288, (u32) var_a1, (s32) var_a2);
                        return -1;
                    }
                    /* Duplicate return node #113. Try simplifying control flow for better match */
                    return var_v0;
                }
                switch (arg3) {                     /* switch 4; irregular */
                case -2:                            /* switch 4 */
                    var_a2_6 = -0xFD;
                    break;
                case -3:                            /* switch 4 */
                    var_a2_6 = -0xBF;
                    break;
                case -4:                            /* switch 4 */
                    var_a2_6 = -0xF9;
                    break;
                default:                            /* switch 4 */
                    var_a2_6 = ((arg3 ^ -5) == 0) ? -0xF5 : -0xFF;
                    break;
                }
                func_00254C58(*(s32 *)0x40A290, 0xB, var_a2_6, 0);
        ; /* m2c: not converted */
block_112:
                var_v0 = 0;
                /* Duplicate return node #113. Try simplifying control flow for better match */
                return var_v0;
            }
        } else {
            return var_v0;
        }
    }
    /* bug: did not emit code for node #104; contents below: */
    var_v0_3 = arg3 ^ -8;
    var_v1 = -0xC0;
}
