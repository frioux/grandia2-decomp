/* Parked: score 9451. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 D_00161800;
extern s32 *D_00161878;
extern s32 D_00161884;
extern s32 D_00161AB8;
extern s32 *D_00161B00;
extern s32 D_00161B04;
extern s32 *D_00161B08;
extern s32 *D_00161B0C;
extern s32 *D_00161B10;
extern s32 D_00164F50;
extern s32 D_170450;
extern s32 D_1708B0;
extern u8 *gItems;
extern s32 ArchiveOpen();
extern s32 *ArchiveRead();
extern u8 *D_00161804;
extern u8 *D_00161AD4;
extern u8 *D_00161AF4;
extern u8 *D_00161AFC;
extern char D_00163708[];
extern char D_00163A88[];
extern s32 ModuleEntry();
extern u8 *PackEntry();
extern s32 *func_0010F410();
extern s32 func_00119F30();
extern s32 func_00131490();
extern s32 func_00145D78();
extern s32 func_00146338();
extern u8 *gPartyMoves;
extern s32 gSpecialBattle;

void BattleLoad(void) {
    u8 sp[2176];
    s32 sp0;
    s16 sp4;
    s16 sp6;
    s16 sp8;
    u16 spA;
    s32 sp10;
    s32 spF0;
    s32 sp100;
    s32 sp870;
    s32 sp874;
    s32 (*temp_a2)(s32, s32, s32);
    s32 (*temp_v1_3)(s8 *);
    s32 (*temp_v1_4)(s8 *);
    s32 *temp_a0;
    s32 *var_s2;
    s32 *var_s2_3;
    s32 *temp_v1_2;
    s32 *temp_v1_5;
    s32 *var_s0;
    s32 *var_s0_2;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s1;
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_9;
    s32 temp_v1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a2;
    s32 var_s1_3;
    s32 var_s2_2;
    s32 var_s3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s8 *var_a1;
    s8 *var_s1;
    s8 *var_s1_2;
    u8 *temp_v0_3;
    u8 *temp_v0_2;
    u8 *temp_v0_4;
    u8 *temp_v0_5;
    u8 *temp_v0_6;
    u8 *temp_v0_7;
    u8 *temp_v0_8;
    u8 *var_a0;
    s32 temp_new;
    temp_v0 = D_00161800;
    if (temp_v0 == 0) {
        temp_v0_2 = func_0010F410(0xC18);
        *((s32 *) 0x170440) = 1;
        *((void **) 0x17043C) = temp_v0_2;
        *((s32 *) 0x170444) = 0;
        ArchiveOpen((s32) STR_0016A8E0, 0xA6);
        ArchiveOpen((s32) STR_0016A8E8, 0x12);
        ArchiveOpen((s32) STR_0016A8F0, 0x3C);
        ArchiveOpen((s32) STR_0016A900, 0x70);
        ArchiveOpen((s32) STR_0016A910, 0x1A4);
        ArchiveOpen((s32) STR_0016A920, 0xCF);
        ArchiveOpen((s32) STR_0016A930, 0x80);
        ArchiveOpen((s32) STR_0016A940, 0xA8);
        ArchiveOpen((s32) STR_0016A950, 0x63);
    }
    temp_new = *((s32 (**)()) 0x1009E8);
    if (temp_v0 == 0) {
        temp_v0_3 = ArchiveRead(2, 7, 0);
        gPartyMoves = temp_v0_3;
        if ((((((temp_v0_3 != 0) && ((temp_v0_4 = ArchiveRead(2, 8, 0), D_00161B00 = temp_v0_4, temp_v0_4 != 0))) && ((temp_v0_5 = ArchiveRead(2, 0xA, 0), D_00161B08 = temp_v0_5, temp_v0_5 != 0))) && ((temp_v0_6 = ArchiveRead(2, 0xC, 0), D_00161B0C = temp_v0_6, temp_v0_6 != 0))) && ((temp_v0_7 = ArchiveRead(2, 9, 0), D_00161B10 = temp_v0_7, temp_v0_7 != 0))) && ((temp_v0_8 = ArchiveRead(2, 6, 0), gItems = temp_v0_8, temp_v0_8 != 0))) {
            if ((*((s8 *) (((u8 *) (&D_00164F50)) + 0x24))) == 1) {
                var_a0 = temp_v0_8;
                var_a1 = (&D_00164F50) + 0x24;
                var_a2 = 0x3FF;
                do {
                    temp_v1 = *((s32 *) (((u8 *) var_a0) + 0x44));
                    if (temp_v1 != 0xFFFFFFFF) {
                        *var_a1 = 0xA;
                    } else
                        if ((*((s32 *) (((u8 *) var_a0) + 0x48))) != temp_v1) {
                        *var_a1 = 0xA;
                    } else {
                        *var_a1 = 0;
                    }
                    var_a2 -= 1;
                    var_a1 += 1;
                    var_a0 += 0x50;
                }
                while (var_a2 >= 0);
            }
            if (ArchiveRead(2, 0x10, D_00161878) != 0) {
                var_s2 = &D_1708B0;
                temp_a2 = temp_new;
                sp0 = PackEntry(D_00161878, 0) + 0x10;
                sp4 = 6;
                spA = 0x100;
                sp6 = 0;
                sp8 = 0;
                temp_a2(6, 0x100, temp_a2);
                (*((s32 (**)()) 0x1009E4))(0, 0x100, sp0);
                var_s0 = &sp10;
                var_a1_2 = 0;
                do {
                    temp_s1 = var_a1_2 + 1;
                    (*((s32 (**)()) 0x100A18))(var_s0, PackEntry(D_00161878, temp_s1), 0, 0);
                    temp_v0_9 = (*((s32 (**)()) 0x100778))(&spF0, &sp870, *var_s0);
                    temp_v1_2 = temp_v0_9 - 8;
                    if (temp_v0_9 != 0) {
                        *temp_v1_2 |= 0x8000;
                    }
                    temp_a0 = var_s2;
                    var_s2 += 0xC;
                    (*((s32 (**)()) 0x100A20))(temp_a0, var_s0, 0, 0x40000000);
                    var_a1_2 = temp_s1;
                    var_s0 += 0x2C;
                }
                while (var_a1_2 < 5);
                *((s32 **) 0x1708F0) = &D_1708B0;
                *((s32 **) 0x170004) = (s32 *) 5;
                (*((s32 (**)()) 0x10077C))((s32 *) 0x170000, 5);
                D_00161AD4 = (u8 *) 0x170000;
                goto block_27;
            }
        }
    } else {
        D_00161B00 = *((void **) (((u8 *) D_00161804) + 0x1E4));
        D_00161AF4 = *((u8 **) (((u8 *) D_00161804) + 0x1F4));
        gPartyMoves = *((u8 **) (((u8 *) D_00161804) + 0x1FC));
        D_00161AFC = *((u8 **) (((u8 *) D_00161804) + 0x200));
        D_00161B04 = *((s32 *) (((u8 *) D_00161804) + 0x1E8));
        D_00161B08 = *((void **) (((u8 *) D_00161804) + 0x1EC));
        D_00161B0C = *((void **) (((u8 *) D_00161804) + 0x1F8));
        D_00161B10 = *((void **) (((u8 *) D_00161804) + 0x204));
        gItems = *((void **) (((u8 *) D_00161804) + 0x1F0));
        D_00161AD4 = *((u8 **) (((u8 *) D_00161804) + 0x1D8));
        block_27:
        func_00131490();
        if (D_00161884 >= 0) {
            var_s1 = D_00163708;
            var_s3 = 0;
            loop_29:
            temp_a1 = *((s32 *) (((u8 *) var_s1) + 0));
            if (temp_a1 != 0) {
                *((void **) (((u8 *) var_s1) + 0xC)) = ArchiveRead(1, temp_a1 - 1, 0);
                (*((s32 (**)()) 0x103E64))(0);
                (*((s32 (**)()) 0x103E64))(0);
                (*((s32 (**)()) 0x103E64))(2);
                if ((*((void **) (((u8 *) var_s1) + 0xC))) != 0) {
                    temp_s0 = ModuleEntry();
                    (*((s32 (**)()) 0x103E64))(0);
                    (*((s32 (**)()) 0x103E64))(2);
                    ((s32 (*)(s8 *)) temp_s0)(var_s1);
                    func_00145D78(var_s1);
                    if (D_00161884 >= 0) {
                        temp_v1_3 = *((s32 (**)()) (((u8 *) var_s1) + 0x18));
                        if (temp_v1_3 != 0) {
                            temp_v1_3(var_s1);
                        }
                        if (D_00161884 >= 0) {
                            goto block_35;
                        }
                    }
                }
            } else {
                block_35:
                var_s3 += 1;
                var_s1 += 0xE0;
                if (var_s3 >= 4) {
                    var_s2_2 = 0;
                    var_s1_2 = D_00163A88;
                    loop_37:
                    temp_a1_2 = *((s32 *) (((u8 *) var_s1_2) + 0));
                    switch (temp_a1_2) {
                        case 0xB:
                        case 0x14:
                        case 0x1C:
                        case 0x3D:
                        case 0x46:
                        case 0x4E:
                        case 0x65:
                        case 0x66:
                        case 0x68:
                            var_v0 = 0xC;
                            block_45:
                        gSpecialBattle = var_v0;
                            var_v0_2 = temp_a1_2 < 0x33;
                            block_46:
                        if (var_v0_2 != 0) {
                            var_a1_3 = temp_a1_2 + 6;
                            goto block_71;
                        }
                            if (temp_a1_2 < 0x64) {
                            var_a1_3 = temp_a1_2 - 0xE;
                            goto block_71;
                        }
                            if (temp_a1_2 < 0x6F) {
                            var_a1_3 = temp_a1_2 + 0x21;
                            goto block_71;
                        }
                            var_v0_3 = 1;
                            if (temp_a1_2 < 0x79) {
                            var_a1_3 = temp_a1_2 + 0x1C;
                            goto block_70;
                        }
                            var_v0_3 = 2;
                            if (temp_a1_2 < 0x83) {
                            var_a1_3 = temp_a1_2 + 0x16;
                            goto block_70;
                        }
                            var_v0_3 = 3;
                            if (temp_a1_2 < 0x8D) {
                            var_a1_3 = temp_a1_2 + 0x10;
                            goto block_70;
                        }
                            var_v0_3 = 4;
                            if (temp_a1_2 < 0x97) {
                            var_a1_3 = temp_a1_2 + 9;
                            goto block_70;
                        }
                            var_v0_3 = 5;
                            if (temp_a1_2 < 0xA1) {
                            var_a1_3 = temp_a1_2 + 2;
                            goto block_70;
                        }
                            var_v0_3 = 6;
                            if (temp_a1_2 < 0xAB) {
                            var_a1_3 = temp_a1_2 - 5;
                            goto block_70;
                        }
                            var_v0_3 = 7;
                            if (temp_a1_2 < 0xB5) {
                            var_a1_3 = temp_a1_2 - 0xC;
                            goto block_70;
                        }
                            var_v0_3 = 8;
                            if (temp_a1_2 < 0xBF) {
                            var_a1_3 = temp_a1_2 - 0x14;
                            goto block_70;
                        }
                            var_v0_3 = 9;
                            if (temp_a1_2 < 0xC9) {
                            var_a1_3 = temp_a1_2 - 0x1A;
                            block_70:
                            gSpecialBattle = var_v0_3;
                            block_71:
                            *((void **) (((u8 *) var_s1_2) + 0x10)) = ArchiveRead(1, var_a1_3, 0);
                        }
                            (*((s32 (**)()) 0x103E64))(0);
                            (*((s32 (**)()) 0x103E64))(0);
                            (*((s32 (**)()) 0x103E64))(2);
                            if ((*((void **) (((u8 *) var_s1_2) + 0x10))) != 0) {
                            *((s32 *) (((u8 *) var_s1_2) + 0x20)) = 0;
                            temp_s0_2 = ModuleEntry();
                            (*((s32 (**)()) 0x103E64))(0);
                            (*((s32 (**)()) 0x103E64))(2);
                            ((s32 (*)(s8 *)) temp_s0_2)(var_s1_2);
                            func_00146338(var_s1_2);
                            if (D_00161884 >= 0) {
                                temp_v1_4 = *((s32 (**)()) (((u8 *) var_s1_2) + 0x18));
                                if (temp_v1_4 != 0) {
                                    temp_v1_4(var_s1_2);
                                }
                                if (D_00161884 >= 0) {
                                    case 0x0:
                                        var_s2_2 += 1;
                                    var_s1_2 += 0x208;
                                    if (var_s2_2 >= 8) {
                                        if (ArchiveRead(2, 0, D_00161878) != 0) {
                                            var_s0_2 = &sp100;
                                            var_s2_3 = &D_170450;
                                            var_s1_3 = 0;
                                            do {
                                                (*((s32 (**)()) 0x100A18))(var_s0_2, PackEntry(D_00161878, var_s1_3), 0, 0);
                                                temp_v0_10 = (*((s32 (**)()) 0x100778))(sp, &sp874, *var_s0_2);
                                                temp_v1_5 = temp_v0_10 - 8;
                                                if (temp_v0_10 != 0) {
                                                    *temp_v1_5 |= 0x8000;
                                                }
                                                var_s1_3 += 1;
                                                (*((s32 (**)()) 0x100A20))(var_s2_3, var_s0_2, 0, 0x40000000);
                                                var_s2_3 += 0xC;
                                                var_s0_2 += 0x2C;
                                            }
                                            while (var_s1_3 < 0x2B);
                                            *((s32 **) (((u8 *) (&D_00161AB8)) + 0)) = &D_170450;
                                            *((s32 *) (((u8 *) (&D_00161AB8)) + 4)) = 0x2B;
                                            (*((s32 (**)()) 0x10077C))(&D_00161AB8, 0x2B);
                                            func_00119F30((s32) D_00161878);
                                            *((s32 *) 0x17042C) = 0;
                                            *((s32 *) 0x170434) = 1;
                                            *((s32 *) 0x170430) = 1;
                                        }
                                    } else {
                                        goto loop_37;
                                    }
                                }
                            }
                        }
                            break;
                        case 0x1D:
                        case 0x1E:
                        case 0x4F:
                            var_v0 = 0xB;
                            goto block_45;
                        case 0x69:
                            var_v0 = 0xA;
                            goto block_45;
                        default:
                            break;
                            var_v0_2 = temp_a1_2 < 0x33;
                            if (gSpecialBattle == 0xC) {
                            var_v0 = 0xD;
                            goto block_45;
                        }
                            goto block_46;
                    }
                } else {
                    goto loop_29;
                }
            }
        }
    }
}
