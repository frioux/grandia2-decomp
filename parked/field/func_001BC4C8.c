/* Score 10027: m2c draft, only repaired until it compiles. Types and control
   flow are not worked out yet. */
#include "common.h"

#define M2C_FIELD(base, type, offset) (*(type)((u8 *)(base) + (offset)))
#define M2C_UNK s32
#define M2C_ERROR(msg) 0
#ifndef NULL
#define NULL 0
#endif

M2C_UNK FieldHeapFree(s32);                         /* extern */
s32 FieldReadData(s32);                             /* extern */
M2C_UNK FieldReadFree(s32);                         /* extern */
s32 FieldReadSectors(s32);                          /* extern */
s32 FieldReadStart(M2C_UNK, M2C_UNK, M2C_UNK *);    /* extern */
s32 FieldReadState(s32);                            /* extern */
M2C_UNK func_001BC3B0(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_001BC430(M2C_UNK, M2C_UNK);            /* extern */
s32 func_00208AE0(s32);                             /* extern */
extern s32 D_00236E6C;
extern s32 D_00236E70;
extern s32 D_00236E74;
extern s32 D_00236E88;
extern M2C_UNK D_002378BC;
extern s32 D_0023A354;
extern s32 D_0023A358;
extern s32 D_0023A35C;
extern s32 D_0023A360;
extern s32 D_0023A364;
extern s32 D_0023A368;
extern s32 D_0023A374;
extern s32 D_0023A378;
extern s32 D_0023A37C;
extern s32 D_0023A380;
extern s32 D_0023A384;
extern s32 D_0023A398;
extern M2C_UNK D_246A98;
extern M2C_UNK FieldHeapAlloc;

s32 func_001BC4C8(void) {
    s32 temp_s0;
    s32 temp_s0_10;
    s32 temp_s0_11;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s0_5;
    s32 temp_s0_6;
    s32 temp_s0_7;
    s32 temp_s0_8;
    s32 temp_s0_9;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;
    s32 temp_s2_7;
    s32 temp_s2_8;
    s32 temp_s3;
    s32 temp_s3_10;
    s32 temp_s3_11;
    s32 temp_s3_2;
    s32 temp_s3_3;
    s32 temp_s3_4;
    s32 temp_s3_5;
    s32 temp_s3_6;
    s32 temp_s3_7;
    s32 temp_s3_8;
    s32 temp_s3_9;
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_11;
    s32 temp_v0_12;
    s32 temp_v0_13;
    s32 temp_v0_14;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 var_a0;
    s32 var_v0;
    s8 var_v1_2;
    u8 var_v1;

    switch (M2C_FIELD(&D_002378BC, s8 *, 0)) {
    case 0:
        *(s32 *)0x246A88 = func_00208AE0(0x118);
        *(s32 *)0x246A8C = 0xA0;
        *(s32 *)0x246A90 = 0;
        func_001BC430(0x240000, 0x240000);
        D_0023A398 = func_00208AE0(0x49000);
        D_0023A358 = func_00208AE0(0x678);
        D_0023A360 = func_00208AE0(0x57C);
        (*(M2C_UNK (**)(s32, M2C_UNK, s32))0x10199C)(D_0023A358, 0, 0x678);
        (*(M2C_UNK (**)(s32, M2C_UNK, s32))0x10199C)(D_0023A360, 0, 0x57C);
        (*(M2C_UNK (**)(s32))0x1003A4)(D_0023A354);
        func_001BC3B0(STR_00240E80, 0xB);
        func_001BC3B0(STR_00240E90, 0xC);
        func_001BC3B0(STR_00240EA0, 0x15);
        func_001BC3B0(STR_00240EB0, 1);
        func_001BC3B0(STR_00240EC0, 9);
        var_v1 = (u8) M2C_FIELD(&D_002378BC, s8 *, 0);
block_4:
        M2C_FIELD(&D_002378BC, s8 *, 0) = (s8) (var_v1 + 1);
    default:
block_29:
        var_v1_2 = M2C_FIELD(&D_002378BC, s8 *, 0);
        break;
    case 1:
        *(s32 *)0x246A98 = FieldReadStart(0xA0, 0, &FieldHeapAlloc);
        *(s32 *)0x240004 = FieldReadStart(0xA0, 1, &FieldHeapAlloc);
        *(s32 *)0x240008 = FieldReadStart(0xA0, 2, &FieldHeapAlloc);
        *(s32 *)0x24000C = FieldReadStart(0xA0, 3, &FieldHeapAlloc);
        *(s32 *)0x240010 = FieldReadStart(0xA0, 4, &FieldHeapAlloc);
        *(s32 *)0x240014 = FieldReadStart(0xA0, 5, &FieldHeapAlloc);
        *(s32 *)0x240018 = FieldReadStart(0xA0, 6, &FieldHeapAlloc);
        *(s32 *)0x24001C = FieldReadStart(0xA0, 7, &FieldHeapAlloc);
        *(s32 *)0x240020 = FieldReadStart(0xA0, 8, &FieldHeapAlloc);
        *(s32 *)0x240024 = FieldReadStart(0xA0, 9, &FieldHeapAlloc);
        var_v1 = M2C_FIELD(&D_002378BC, u8 *, 0x78BC);
        *(s32 *)0x240028 = FieldReadStart(0xA0, 0xA, &FieldHeapAlloc);
        goto block_4;
    case 2:
        temp_s3 = *((((s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC) - 2) * 4) + &D_246A98);
        var_v1_2 = (s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC);
        if (FieldReadState(temp_s3) == 2) {
            temp_s0 = FieldReadSectors(temp_s3) << 0xB;
            temp_s2 = func_00208AE0(temp_s0);
            temp_v0 = FieldReadData(temp_s3);
            (*(M2C_UNK (**)(s32, s32, s32))0x1007B4)(temp_s2, temp_v0, temp_s0 >> 5);
            FieldHeapFree(temp_v0);
            var_a0 = temp_s3;
            D_0023A35C = temp_s2;
block_28:
            FieldReadFree(var_a0);
            M2C_FIELD(&D_002378BC, u8 *, 0x78BC) = (u8) (M2C_FIELD(&D_002378BC, u8 *, 0x78BC) + 1);
            goto block_29;
        }
        break;
    case 3:
        temp_s3_2 = *((((s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC) - 2) * 4) + &D_246A98);
        var_v1_2 = (s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC);
        if (FieldReadState(temp_s3_2) == 2) {
            temp_s0_2 = FieldReadSectors(temp_s3_2) << 0xB;
            temp_s2_2 = func_00208AE0(temp_s0_2);
            temp_v0_2 = FieldReadData(temp_s3_2);
            (*(s32 (**)())0x1007B4)(temp_s2_2, temp_v0_2, temp_s0_2 >> 5);
            FieldHeapFree(temp_v0_2);
            var_a0 = temp_s3_2;
            D_0023A364 = temp_s2_2;
            goto block_28;
        }
        break;
    case 4:
        temp_s3_3 = *((((s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC) - 2) * 4) + &D_246A98);
        var_v1_2 = (s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC);
        if (FieldReadState(temp_s3_3) == 2) {
            temp_s0_3 = FieldReadSectors(temp_s3_3) << 0xB;
            temp_s2_3 = func_00208AE0(temp_s0_3);
            temp_v0_3 = FieldReadData(temp_s3_3);
            (*(s32 (**)())0x1007B4)(temp_s2_3, temp_v0_3, temp_s0_3 >> 5);
            FieldHeapFree(temp_v0_3);
            var_a0 = temp_s3_3;
            D_0023A374 = temp_s2_3;
            goto block_28;
        }
        break;
    case 5:
        temp_s3_4 = *((((s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC) - 2) * 4) + &D_246A98);
        var_v1_2 = (s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC);
        if (FieldReadState(temp_s3_4) == 2) {
            temp_s0_4 = FieldReadSectors(temp_s3_4) << 0xB;
            temp_s2_4 = func_00208AE0(temp_s0_4);
            temp_v0_4 = FieldReadData(temp_s3_4);
            (*(s32 (**)())0x1007B4)(temp_s2_4, temp_v0_4, temp_s0_4 >> 5);
            FieldHeapFree(temp_v0_4);
            var_a0 = temp_s3_4;
            D_0023A380 = temp_s2_4;
            goto block_28;
        }
        break;
    case 6:
        temp_s3_5 = *((((s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC) - 2) * 4) + &D_246A98);
        var_v1_2 = (s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC);
        if (FieldReadState(temp_s3_5) == 2) {
            temp_s0_5 = FieldReadSectors(temp_s3_5) << 0xB;
            temp_s2_5 = func_00208AE0(temp_s0_5);
            temp_v0_5 = FieldReadData(temp_s3_5);
            (*(s32 (**)())0x1007B4)(temp_s2_5, temp_v0_5, temp_s0_5 >> 5);
            FieldHeapFree(temp_v0_5);
            var_a0 = temp_s3_5;
            D_0023A37C = temp_s2_5;
            goto block_28;
        }
        break;
    case 7:
        temp_s3_6 = *((((s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC) - 2) * 4) + &D_246A98);
        var_v1_2 = (s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC);
        if (FieldReadState(temp_s3_6) == 2) {
            temp_s0_6 = FieldReadSectors(temp_s3_6) << 0xB;
            temp_s2_6 = func_00208AE0(temp_s0_6);
            temp_v0_6 = FieldReadData(temp_s3_6);
            (*(s32 (**)())0x1007B4)(temp_s2_6, temp_v0_6, temp_s0_6 >> 5);
            FieldHeapFree(temp_v0_6);
            var_a0 = temp_s3_6;
            D_0023A378 = temp_s2_6;
            goto block_28;
        }
        break;
    case 8:
        temp_s3_7 = *((((s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC) - 2) * 4) + &D_246A98);
        var_v1_2 = (s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC);
        if (FieldReadState(temp_s3_7) == 2) {
            temp_s0_7 = FieldReadSectors(temp_s3_7) << 0xB;
            temp_s2_7 = func_00208AE0(temp_s0_7);
            temp_v0_7 = FieldReadData(temp_s3_7);
            (*(s32 (**)())0x1007B4)(temp_s2_7, temp_v0_7, temp_s0_7 >> 5);
            FieldHeapFree(temp_v0_7);
            var_a0 = temp_s3_7;
            D_0023A384 = temp_s2_7;
            goto block_28;
        }
        break;
    case 9:
        var_v1_2 = (s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC);
        if (FieldReadState(*((((s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC) - 2) * 4) + &D_246A98)) == 2) {
            temp_s3_8 = *((((s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC) - 2) * 4) + &D_246A98);
            var_v1_2 = (s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC);
            if (FieldReadState(temp_s3_8) == 2) {
                temp_s0_8 = FieldReadSectors(temp_s3_8) << 0xB;
                temp_s2_8 = func_00208AE0(temp_s0_8);
                temp_v0_8 = FieldReadData(temp_s3_8);
                (*(s32 (**)())0x1007B4)(temp_s2_8, temp_v0_8, temp_s0_8 >> 5);
                FieldHeapFree(temp_v0_8);
                var_a0 = temp_s3_8;
                D_0023A368 = temp_s2_8;
                goto block_28;
            }
        }
        break;
    case 10:
        temp_s3_9 = *((((s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC) - 2) * 4) + &D_246A98);
        var_v1_2 = (s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC);
        if (FieldReadState(temp_s3_9) == 2) {
            temp_s0_9 = FieldReadSectors(temp_s3_9) << 0xB;
            temp_v0_9 = func_00208AE0(temp_s0_9);
            (*(s32 (**)())0x10199C)(temp_v0_9, 0, temp_s0_9);
            temp_v0_10 = FieldReadData(temp_s3_9);
            (*(s32 (**)())0x1007B4)(temp_v0_9, temp_v0_10, temp_s0_9 >> 5);
            FieldHeapFree(temp_v0_10);
            var_a0 = temp_s3_9;
            D_00236E6C = temp_v0_9;
            goto block_28;
        }
        break;
    case 11:
        temp_s3_10 = *((((s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC) - 2) * 4) + &D_246A98);
        var_v1_2 = (s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC);
        if (FieldReadState(temp_s3_10) == 2) {
            temp_s0_10 = FieldReadSectors(temp_s3_10) << 0xB;
            temp_v0_11 = func_00208AE0(temp_s0_10);
            (*(s32 (**)())0x10199C)(temp_v0_11, 0, temp_s0_10);
            temp_v0_12 = FieldReadData(temp_s3_10);
            (*(s32 (**)())0x1007B4)(temp_v0_11, temp_v0_12, temp_s0_10 >> 5);
            FieldHeapFree(temp_v0_12);
            D_00236E70 = temp_v0_11;
            var_a0 = temp_s3_10;
            D_00236E88 = temp_s0_10;
            goto block_28;
        }
        break;
    case 12:
        temp_s3_11 = *((((s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC) - 2) * 4) + &D_246A98);
        var_v1_2 = (s8) M2C_FIELD(&D_002378BC, u8 *, 0x78BC);
        if (FieldReadState(temp_s3_11) == 2) {
            temp_s0_11 = FieldReadSectors(temp_s3_11) << 0xB;
            temp_v0_13 = func_00208AE0(temp_s0_11);
            (*(s32 (**)())0x10199C)(temp_v0_13, 0, temp_s0_11);
            temp_v0_14 = FieldReadData(temp_s3_11);
            (*(s32 (**)())0x1007B4)(temp_v0_13, temp_v0_14, temp_s0_11 >> 5);
            FieldHeapFree(temp_v0_14);
            var_a0 = temp_s3_11;
            D_00236E74 = temp_v0_13;
            goto block_28;
        }
        break;
    }
    var_v0 = 0;
    if (var_v1_2 == 0xD) {
        M2C_FIELD(&D_002378BC, s8 *, 0) = 0;
        var_v0 = 1;
    }
    return var_v0;
}
