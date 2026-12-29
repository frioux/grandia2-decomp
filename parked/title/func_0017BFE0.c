/* score 12233: m2c's draft made to compile; the state machine is not hand-written yet */
#include "common.h"
#include "slots.h"

extern s32 func_00179B70();
extern void FadeBegin(s32, s32 *, s8 *);
extern void *CardGetPort(s32, s32);
extern void CardStartMount(s32);
extern void CardClosePort();
extern void CardUpdate(s32, s32);
extern void CardSetSaveData(s32, s32 *);
extern s32 CardShowMessage();
extern void func_0017ADF0(s32, s32);
extern s32 func_0017AF78(s32);
extern s32 CardLoadSlot(s32, s32);
extern s32 CardAnalyzeSaveSize();
extern s32 CardGetState();
extern void CardScreenClose();
extern void func_0017BD20();
extern void func_0017BDA0(s32);
extern void func_0017C9F0();
extern void func_0017EB20(s32, s32 *, s32, s32);
extern s32 gCardMessageRows;
extern s32 gCardPortShown;
extern s32 D_00187B60;
extern s32 D_00187B64;
extern s32 D_00187B6C;
extern s8 gTitleFading;
extern u16 gTitleResult;
extern s32 D_00187C28;
extern s32 D_00187C50;
extern void *titlePad;
extern s32 D_00187C70;
extern s32 D_00187CB8;
extern s16 *D_0018BA80;
extern s32 D_0018BA84;
extern s32 D_0018C804;
extern s32 D_0018C808;
extern s32 D_0018C83C;
extern s32 (*D_001002A0)(s32);
extern s32 D_0018EF94;
extern s32 D_0018EF98;
extern u32 *D_00104010;
extern s32 (*D_0010199C)(s32 *, s32, s32);
extern s32 D_0018EF9C;
extern s32 (*D_00100810)(s32, s32 *, s32);

void func_0017BFE0(void) {
    s32 sp10;
    s32 sp14;
    s32 sp18;
    s32 *var_a1;
    s32 *temp_s2;
    s32 *var_s2;
    s32 *var_s2_2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a2;
    s32 temp_s0;
    s32 temp_s0_2;
    u16 temp_s3;
    s32 temp_s3_2;
    s32 temp_s3_3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_6;
    s32 var_a1_2;
    s32 var_s1;
    s32 var_s3;
    s32 var_s6;
    s32 var_v0;
    s32 var_v0_2;
    u32 *temp_v1;
    u32 *temp_v1_2;
    void *temp_s7;
    var_s3 = *((s32 *) (((u8 *) (&D_00187C70)) + 8));
    sp10 = 0xA;
    sp10 = (D_00187C28 != 0) ? (0x17) : (sp10);
    var_s2 = D_0018BA80;
    var_s6 = *((s32 *) (((u8 *) (&D_00187C70)) + 0));
    do {
    }
    while (0);
    sp14 = *((s32 *) (((u8 *) (&D_00187C70)) + 4));
    gCardPortShown = var_s3;
    sp18 = D_00187B64;
    temp_s7 = CardGetPort(var_s3, D_00187B64);
    do {
    }
    while (0);
    if (D_001002A0(var_s3) != 0) {
        CardUpdate(var_s3, var_s6);
    } else {
        temp_s0 = D_00187CB8;
        switch (temp_s0) {
            case 1:
                temp_a0 = D_0018EF94;
                do {
            }
            while (0);
                D_00187B6C = 0;
                if ((temp_a0 == 3) && ((*((s32 *) (((u8 *) temp_s7) + 0x4C))) != 1)) {
                func_0017AF78(2);
                do {
                }
                while (0);
                *var_s2 = 2;
                D_0018EF98 = 0;
                D_00187CB8 = 5;
            } else {
                temp_v0 = CardGetState();
                if (temp_v0 != 6) {
                    D_0018EF94 = temp_v0;
                }
            }
                block_112:
            block_113:
            *((s32 *) (((u8 *) (&D_00187C70)) + 0)) = var_s6;
                D_00187B64 = sp18;
                *((s32 *) (((u8 *) (&D_00187C70)) + 4)) = sp14;
                *((s32 *) (((u8 *) (&D_00187C70)) + 8)) = var_s3;
                gCardPortShown = var_s3;
                CardUpdate(var_s3, var_s6);
                if (D_00187CB8 != 0) {
                temp_v1 = D_00104010;
                if ((*temp_v1) == 0) {
                    *temp_v1 = 3;
                    return;
                }
            } else {
                temp_v1_2 = D_00104010;
                if (((u32) (*temp_v1_2)) >= 3U) {
                    *temp_v1_2 = 0;
                }
                return;
            }
                break;
            case 2:
                if (D_0018EF98 == 0) {
                temp_v0_2 = D_00187B6C;
                if (temp_v0_2 == 0) {
                    CardShowMessage(var_s1);
                    D_0010199C(D_0018BA80, 0, sp10 * 0x3C);
                }
                if (sp10 >= temp_v0_2) {
                    if (CardGetState() == 6) {
                        if (D_00187B6C != 0) {
                            temp_s2 = (s32 *) (((u8 *) var_s2) + ((D_00187B6C * 0x3C) - 0x3C));
                            if ((*temp_s2) == 0) {
                                *temp_s2 = CardAnalyzeSaveSize();
                            } else {
                                CardAnalyzeSaveSize();
                            }
                            func_0017ADF0(var_s3, D_00187B6C - 1);
                            var_s2 = (s32 *) (((u8 *) temp_s2) + 0x3C);
                        }
                        var_v0 = D_00187B6C + 1;
                        if (D_00187B6C < sp10) {
                            *var_s2 = CardLoadSlot(var_s3, D_00187B6C);
                            var_v0 = D_00187B6C + 1;
                        }
                        D_00187B6C = var_v0;
                    }
                    temp_a0_2 = *var_s2;
                    if (temp_a0_2 != 0xFFFFFF01) {
                        if (temp_a0_2 == 0xFFFFFF03) {
                            goto block_27;
                        }
                    } else {
                        block_27:
                        D_00187CB8 = 3;
                        *D_0018BA80 = temp_a0_2;
                        *D_00104010 = 0;
                    }
                } else {
                    D_00187CB8 = 3;
                }
                goto block_113;
            }
                if (CardAnalyzeSaveSize() == 0) {
                if (D_00187B60 < 0) {
                    func_0017EB20(D_0018C83C, &D_00187C50, 4, 0x200);
                    gCardMessageRows = 1;
                    D_00187B60 = 0x3C;
                } else
                    if (D_00187B60 != 0) {
                    D_00187B60 -= 1;
                } else {
                    CardSetSaveData(D_0018BA84, &D_00187C50);
                    D_00187CB8 = 1;
                    gTitleFading = -1;
                    gTitleResult = 0x10000;
                    FadeBegin(1, &gTitleResult, &gTitleFading);
                    CardScreenClose();
                }
            } else {
                func_0017AF78(2);
                *D_0018BA80 = temp_s0;
                do {
                    D_00187CB8 = 5;
                }
                while (0);
                var_a1 = &D_00187C50;
                D_0018EF98 = 0;
                block_71:
                func_0017EB20(D_0018C804, var_a1, 0xA, 0x200);
                goto block_112;
            }
                break;
            case 3:
                D_0018EF94 = 6;
                D_00187CB8 = 4;
                goto block_112;
            case 4:
                temp_v1_3 = *var_s2;
                if ((temp_v1_3 == 0xFFFFFF01) || (temp_v1_3 == 0xFFFFFF03)) {
                func_0017ADF0(var_s3, 0);
            } else {
                func_0017C9F0();
                func_0017BD20((s32 *) (((u8 *) D_0018BA80) + (var_s6 * 0x3C)), &D_0018BA80);
            }
                D_00187CB8 += 1;
                goto block_112;
            case 5:
                D_00187CB8 = 0;
                goto block_112;
            case 6:
                CardShowMessage();
                if (CardLoadSlot(var_s3, var_s6) == 0) {
                D_0018EF94 = 3;
                D_0018EF98 = 1;
                D_00187CB8 = 1;
            } else {
                func_0017AF78(2);
                *var_s2 = 2;
                D_00187CB8 = 5;
                block_70:
                var_a1 = &D_00187C50;
                goto block_71;
            }
                goto block_112;
            case 7:
                D_00187CB8 = 1;
                CardShowMessage();
                func_0017BDA0(var_s3);
                CardClosePort(temp_s3_3);
                CardStartMount(var_s3);
                goto block_112;
            default:
                D_0018EF94 = 0x4;
                if ((D_00187C28 == 1) && ((*((s32 *) (((u8 *) titlePad) + 8))) & 0x200)) {
                temp_v1_4 = D_0018EF9C;
                var_s1 = temp_v1_4;
                var_s2_2 = (s32 *) (((u8 *) D_0018BA80) + (temp_v1_4 * 0x3C));
                if (1 != 0) {
                    do {
                        temp_a0_3 = (var_s1 - (D_0018EF9C - 3)) | 0x20000;
                        var_s1 += 1;
                        D_00100810(temp_a0_3, STR_0018CDE0, *var_s2_2);
                        var_s2_2 += 0xf;
                    }
                    while (var_s1 < (D_0018EF9C + 6));
                }
                var_s2 = D_0018BA80;
            }
                if (((u32) ((*var_s2) - 1)) < 2U) {
                if ((*((s32 *) (((u8 *) titlePad) + 0x10))) & 2) {
                    CardClosePort(temp_v1_4);
                    CardStartMount(var_s3);
                    D_00187CB8 = 1;
                    CardShowMessage();
                }
            } else {
                if ((*var_s2) == 0xFFFFFF01) {
                    temp_s0_2 = *((s32 *) (((u8 *) temp_s7) + 0x4C));
                    var_a1_2 = sp18;
                    if (temp_s0_2 == 1) {
                        sp18 = 0xE800;
                        CardClosePort(var_s2);
                        CardStartMount(var_s3);
                        D_00187CB8 = temp_s0_2;
                        CardShowMessage();
                        goto block_70;
                    }
                    goto block_72;
                }
                var_a1_2 = sp18;
                if ((*((s32 *) (((u8 *) temp_s7) + 0x4C))) == 0) {
                    sp18 = 0xE800;
                    CardClosePort(temp_v1_4);
                    CardStartMount(var_s3);
                    D_00187CB8 = 1;
                    CardShowMessage();
                    func_0017EB20(D_0018C804, &D_00187C50, 0xA, 0x200);
                    *D_00104010 = 0;
                } else {
                    block_72:
                    if (var_a1_2 == 0xE800) {
                        if (((*var_s2) != 0xFFFFFF01) && ((*var_s2) != 0xFFFFFF03)) {
                            temp_a0_4 = *((s32 *) (((u8 *) titlePad) + 0x10));
                            if (temp_a0_4 & 4) {
                                if ((*((s32 *) ((var_s6 * 0x3C) + ((u8 *) D_0018BA80)))) == 0) {
                                    func_0017EB20(D_0018C808, &D_00187C50, 0xA, 0x200);
                                    sp18 = 0xE810;
                                    func_00179B70(0);
                                    D_00187B60 = -1;
                                } else {
                                    func_00179B70(0);
                                }
                            } else {
                                if (temp_a0_4 & 0x20) {
                                    var_s6 += 1;
                                } else {
                                    var_s6 = (temp_a0_4 & 0x18) ? (var_s6 - 1) : (var_s6);
                                }
                                if (var_s6 < 0) {
                                    var_s6 = sp10 - 1;
                                    D_0018EF9C = (s32) (sp10 - 6);
                                    func_0017C9F0();
                                }
                                if (var_s6 >= sp10) {
                                    var_s6 = 0;
                                    D_0018EF9C = 0;
                                    func_0017C9F0();
                                }
                                var_v0_2 = var_s6 < D_0018EF9C;
                                if (var_s6 >= (D_0018EF9C + 6)) {
                                    D_0018EF9C = (s32) (D_0018EF9C + 1);
                                    func_0017C9F0();
                                    var_v0_2 = var_s6 < D_0018EF9C;
                                }
                                if (var_v0_2 != 0) {
                                    D_0018EF9C = (s32) (D_0018EF9C - 1);
                                    func_0017C9F0();
                                }
                                if ((*((s32 *) (((u8 *) titlePad) + 0x10))) & 0x30) {
                                    func_00179B70(0);
                                    func_0017BD20((s32 *) (((u8 *) D_0018BA80) + (var_s6 * 0x3C)));
                                }
                            }
                            goto block_95;
                        }
                        if ((*((s32 *) (((u8 *) titlePad) + 0x10))) & 0x34) {
                            func_00179B70();
                            block_95:
                            if (!((*((s32 *) (((u8 *) titlePad) + 0x10))) & 0x34)) {
                                goto block_97;
                            }
                        } else {
                            block_97:
                            temp_a2 = *((s32 *) (((u8 *) titlePad) + 0x10));
                            if (temp_a2 & 2) {
                                func_00179B70();
                                *D_00104010 = 0;
                                CardScreenClose();
                            } else {
                                temp_s3 = (temp_a2 & 0x10000) ? (var_s3 + 1) : (var_s3);
                                temp_s3_2 = (temp_a2 & 0x20000) ? (temp_s3 - 1) : (temp_s3);
                                temp_s3_3 = (temp_s3_2 <= (-1)) ? (1) : (temp_s3_2);
                                var_s3 = (temp_s3_3 >= 2) ? (0) : (temp_s3_3);
                                gCardPortShown = var_s3;
                                if (temp_a2 & 0x30000) {
                                    func_00179B70();
                                    D_00187CB8 = 7;
                                }
                            }
                        }
                    } else {
                        temp_v1_6 = *((s32 *) (((u8 *) titlePad) + 0x10));
                        if (temp_v1_6 & 0x40) {
                            sp14 = 0;
                            func_00179B70();
                        } else
                            if (temp_v1_6 & 0x80) {
                            sp14 = 1;
                            func_00179B70(var_a1);
                        } else
                            if (temp_v1_6 & 4) {
                            func_00179B70();
                            if (sp14 == 0) {
                                D_00187CB8 = 6;
                            } else {
                                func_0017EB20(D_0018C804, &D_00187C50, 0xA, 0x200);
                            }
                            sp18 = 0xE800;
                        } else
                            if (temp_v1_6 & 2) {
                            func_0017EB20(D_0018C804, &D_00187C50, 0xA, 0x200);
                            sp18 = 0xE800;
                            func_00179B70();
                        }
                    }
                }
            }
                goto block_113;
        }
    }
}
