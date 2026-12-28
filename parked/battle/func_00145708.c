/* Parked: m2c draft made to compile. */
#include "common.h"
extern u8 jtbl_0016AAE0[];

extern s32 *D_00161878;
extern s32 D_00161AC0;
extern s32 D_00161AC8;
extern s32 *D_00161AD0;
extern s32 *D_00161B14;
extern s32 D_00161B18;
extern s32 D_170658;
extern s32 D_170788;
extern s32 D_170848;
extern s32 D_1708A8;
extern s32 * ArchiveReadAsync();
extern u8 * PackEntry();
extern s32 * PackEntryCopy();
extern s32  func_0010FCD0();
extern s32  func_0011F588();
extern s32  func_00131630();
extern s32  func_00139190();
extern s32  func_0015DEA8();

void func_00145708(void) {
    u8 sp[2272];
    u8 *sp450;
    u8 *sp460;
    s32 sp464;
    s32 sp470;
    u8 *sp730;
    s32 sp734;
    s32 sp740;
    u8 *sp8A0;
    u8 *sp8B0;
    u8 *sp8C0;
    s32 sp8C4;
    s32 sp8D0;
    s32 sp8D4;
    s32 sp8D8;
    s32 sp8DC;
    s32 *temp_a0_2;
    s32 *temp_a0_3;
    s32 *var_s1_3;
    s32 *var_s1_4;
    s32 *var_s2;
    s32 *var_s2_2;
    s32 *var_s3;
    s32 *temp_v1_2;
    s32 *temp_v1_5;
    s32 *temp_v1_7;
    s32 *temp_v1_8;
    s32 *var_s0;
    s32 *var_s0_2;
    s32 *var_s0_3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_6;
    s32 temp_v1_9;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s2_3;
    s32 var_s2_4;
    s32 var_v1;
    s32 var_v1_2;
    u32 temp_a0;
    void **var_a0;
    u8 *var_a1;

    temp_v0 = *(s32 *)0x170430;
    temp_a0 = temp_v0 - 1;
    if (temp_a0 < 9U) {
        switch (temp_v0) {                          
        case 1:                                     
            temp_v1 = *(s32 *)0x170434;
            switch (temp_v1) {                      
            case 1:                                 
                if (ArchiveReadAsync(2, 1, D_00161878) != 0) {
                    *(s32 *)0x170434 += 1;
                }
                break;
            case 2:                                 
                var_s0 = sp;
                var_s2 = &D_170658;
                var_s1 = 0;
                do {
                    (*(s32 (**)())0x100A18)(var_s0, PackEntry(D_00161878, var_s1 + 0x28), 0, 0);
                    temp_v0_2 = (*(s32 (**)())0x100778)(&sp450, &sp8D0, *var_s0);
                    temp_v1_2 = temp_v0_2 - 8;
                    if (temp_v0_2 != 0) {
                        *temp_v1_2 |= 0x8000;
                    }
                    var_s1 += 1;
                    (*(s32 (**)())0x100A20)(var_s2, var_s0, 0, 0x40000000);
                    var_s2 += 0xC;
                    var_s0 += 0x2C;
                } while (var_s1 < 0x19);
                (*(s32 *)((u8 *)(&D_00161AC0) + 4)) = 0x19;
                (*(s32 **)((u8 *)(&D_00161AC0) + 0)) = &D_170658;
                *(s32 *)0x170434 += 1;
                *(s32 *)0x170438 = 0;
                break;
            case 3:                                 
                temp_v1_3 = *(s32 *)0x170438;
                if (temp_v1_3 < 0x19) {
                    sp464 = 1;
                    var_a0 = &sp460;
                    var_a1 = (temp_v1_3 * 0xC) + &D_170658;
                    sp460 = var_a1;
block_52:
                    (*(s32 (**)())0x10077C)(var_a0, var_a1);
                    *(s32 *)0x170438 += 1;
                } else {
                    *(s32 *)0x170434 = 1;
block_61:
                    *(s32 *)0x170430 += 1;
                }
                break;
            }
            break;
        case 2:                                     
            temp_v1_4 = *(s32 *)0x170434;
            switch (temp_v1_4) {                    
            case 1:                                 
                var_s0_2 = &sp470;
                var_s2_2 = &D_170788;
                var_s1_2 = 0xF;
                do {
                    (*(s32 (**)())0x100A18)(var_s0_2, PackEntry(D_00161878, 0x27), 0, 0);
                    temp_v0_3 = (*(s32 (**)())0x100778)(&sp460, &sp8D4, *var_s0_2);
                    temp_v1_5 = temp_v0_3 - 8;
                    if (temp_v0_3 != 0) {
                        *temp_v1_5 |= 0x8000;
                    }
                    var_s1_2 -= 1;
                    (*(s32 (**)())0x100A20)(var_s2_2, var_s0_2, 0, 0x40000000);
                    var_s2_2 += 0xC;
                    var_s0_2 += 0x2C;
                } while (var_s1_2 >= 0);
                (*(s32 *)((u8 *)(&D_00161AC8) + 4)) = 0x10;
                *(s32 *)0x170434 = (s32) (*(s32 *)0x170434 + 1);
                (*(s32 **)((u8 *)(&D_00161AC8) + 0)) = &D_170788;
                *(s32 *)0x170438 = 0;
                break;
            case 2:                                 
                temp_v1_6 = *(s32 *)0x170438;
                if (temp_v1_6 < 0x10) {
                    sp734 = 1;
                    var_a0 = &sp730;
                    var_a1 = (temp_v1_6 * 0xC) + &D_170788;
                    sp730 = var_a1;
                    goto block_52;
                }
                *(s32 *)0x170434 = 3;
                break;
            case 3:                                 
                var_s1_3 = &D_00161B18;
                var_s0_3 = &sp740;
                var_s3 = &D_170848;
                var_s2_3 = 3;
                do {
                    if ((*(s32 *)((u8 *)(var_s1_3) + 0x48)) == 0) {
                        var_v1 = 0;
                    } else {
                        var_v1 = *(*(s32 **)((u8 *)(var_s1_3) + 0x120)) - 1;
                    }
                    (*(s32 (**)())0x100A18)(var_s0_3, PackEntry(D_00161878, var_v1 + 0x20), 0, 0);
                    temp_v0_4 = (*(s32 (**)())0x100778)(&sp8A0, &sp8D8, *var_s0_3);
                    temp_v1_7 = temp_v0_4 - 8;
                    if (temp_v0_4 != 0) {
                        *temp_v1_7 |= 0x8000;
                    }
                    temp_a0_2 = var_s3;
                    var_s3 += 0xC;
                    (*(s32 (**)())0x100A20)(temp_a0_2, var_s0_3, 0, 0x40000000);
                    var_s0_3 += 0x2C;
                    var_s2_3 -= 1;
                    var_s1_3 += 0x254;
                } while (var_s2_3 >= 0);
                var_s2_4 = 3;
                var_s1_4 = &D_00161B18;
                do {
                    if ((*(s32 *)((u8 *)(var_s1_4) + 0x48)) == 0) {
                        var_v1_2 = 0;
                    } else {
                        var_v1_2 = *(*(s32 **)((u8 *)(var_s1_4) + 0x120)) - 1;
                    }
                    (*(s32 (**)())0x100A18)(var_s0_3, PackEntry(D_00161878, var_v1_2 + 0x19), 0, 0);
                    temp_v0_5 = (*(s32 (**)())0x100778)(&sp8B0, &sp8DC, *var_s0_3);
                    temp_v1_8 = temp_v0_5 - 8;
                    if (temp_v0_5 != 0) {
                        *temp_v1_8 |= 0x8000;
                    }
                    temp_a0_3 = var_s3;
                    var_s3 += 0xC;
                    (*(s32 (**)())0x100A20)(temp_a0_3, var_s0_3, 0, 0x40000000);
                    var_s0_3 += 0x2C;
                    var_s2_4 -= 1;
                    var_s1_4 += 0x254;
                } while (var_s2_4 >= 0);
                *(s32 **)0x170004 = (s32 *)8;
                *(s32 *)0x170434 = (s32) (*(s32 *)0x170434 + 1);
                *(s32 **)0x1708A8 = &D_170848;
                *(s32 *)0x170438 = 0;
                break;
            case 4:                                 
                temp_v1_9 = *(s32 *)0x170438;
                if (temp_v1_9 < 8) {
                    sp8C4 = 1;
                    var_a0 = &sp8C0;
                    var_a1 = (temp_v1_9 * 0xC) + &D_170848;
                    sp8C0 = var_a1;
                    goto block_52;
                }
                D_00161AD0 = &D_1708A8;
                *(s32 *)0x170434 = 1;
                *(s32 *)0x170430 += 1;
                break;
            }
            break;
        case 3:                                     
            func_00139190(D_00161878);
block_60:
            goto block_61;
        case 4:                                     
            func_0011F588(D_00161878);
            goto block_60;
        case 5:                                     
            func_0015DEA8(D_00161878);
            goto block_60;
        case 6:                                     
            func_00131630((s32) D_00161878);
            goto block_60;
        case 7:                                     
            D_00161B14 = PackEntryCopy(D_00161878, 9);
            *(s32 *)0x170430 += 1;
            break;
        case 8:                                     
            func_0010FCD0(D_00161878);
            goto block_60;
        case 9:                                     
            if ((*(s32 (**)())0x10224C)(*(s32 *)((temp_a0 * 4) + jtbl_0016AAE0)) == 0) {
                *(s32 *)0x170430 = 0;
            }
            break;
        }
    }
}
