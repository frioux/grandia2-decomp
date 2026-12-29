/* score 12233: m2c's draft made to compile; the state machine is not hand-written yet */
#include "common.h"
#include "slots.h"

extern s32 SoundPlayEffect();
extern void FadeBegin(s32, s32 *, s8 *);
extern void *CardGetPort(s32, s32);
extern void CardStartMount(s32);
extern void CardClosePort();
extern void CardUpdate(s32, s32);
extern void CardSetSaveData(s32, s32 *);
extern s32 CardShowMessage();
extern void CardReadSlotSummary(s32, s32);
extern s32 CardDrawKindMessage(s32);
extern s32 CardLoadSlot(s32, s32);
extern s32 CardAnalyzeSaveSize();
extern s32 CardGetState();
extern void CardScreenClose();
extern void CardDrawSaveName();
extern void CardDrawPortLabel(s32);
extern void CardRowsDraw();
extern void TextDrawSjisProportional(s32, s32 *, s32, s32);
extern s32 gCardMessageRows;
extern s32 gCardPortShown;
extern s32 D_00187B60;
extern s32 D_00187B64;
extern s32 D_00187B6C;
extern s8 gTitleFading;
extern u16 gTitleResult;
extern s32 gTitleDebugMenu;
extern s32 titleCardTextTexList;
extern void *titlePad;
extern s32 D_00187C70;
extern s32 gCardScreenPhase;
extern s16 *gCardFileList;
extern s32 gCardSaveContents;
extern s32 D_0018C804;
extern s32 D_0018C808;
extern s32 D_0018C83C;
extern s32 (*D_001002A0)(s32);
extern s32 D_0018EF94;
extern s32 D_0018EF98;
extern u32 *D_00104010;
extern s32 (*D_0010199C)(s32 *, s32, s32);
extern s32 gCardListTop;
extern s32 (*D_00100810)(s32, s32 *, s32);

void CardPageUpdate(void) {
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
    sp10 = (gTitleDebugMenu != 0) ? (0x17) : (sp10);
    var_s2 = gCardFileList;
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
        temp_s0 = gCardScreenPhase;
        switch (temp_s0) {
            case 1:
                temp_a0 = D_0018EF94;
                do {
            }
            while (0);
                D_00187B6C = 0;
                if ((temp_a0 == 3) && ((*((s32 *) (((u8 *) temp_s7) + 0x4C))) != 1)) {
                CardDrawKindMessage(2);
                do {
                }
                while (0);
                *var_s2 = 2;
                D_0018EF98 = 0;
                gCardScreenPhase = 5;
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
                if (gCardScreenPhase != 0) {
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
                    D_0010199C(gCardFileList, 0, sp10 * 0x3C);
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
                            CardReadSlotSummary(var_s3, D_00187B6C - 1);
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
                        gCardScreenPhase = 3;
                        *gCardFileList = temp_a0_2;
                        *D_00104010 = 0;
                    }
                } else {
                    gCardScreenPhase = 3;
                }
                goto block_113;
            }
                if (CardAnalyzeSaveSize() == 0) {
                if (D_00187B60 < 0) {
                    TextDrawSjisProportional(D_0018C83C, &titleCardTextTexList, 4, 0x200);
                    gCardMessageRows = 1;
                    D_00187B60 = 0x3C;
                } else
                    if (D_00187B60 != 0) {
                    D_00187B60 -= 1;
                } else {
                    CardSetSaveData(gCardSaveContents, &titleCardTextTexList);
                    gCardScreenPhase = 1;
                    gTitleFading = -1;
                    gTitleResult = 0x10000;
                    FadeBegin(1, &gTitleResult, &gTitleFading);
                    CardScreenClose();
                }
            } else {
                CardDrawKindMessage(2);
                *gCardFileList = temp_s0;
                do {
                    gCardScreenPhase = 5;
                }
                while (0);
                var_a1 = &titleCardTextTexList;
                D_0018EF98 = 0;
                block_71:
                TextDrawSjisProportional(D_0018C804, var_a1, 0xA, 0x200);
                goto block_112;
            }
                break;
            case 3:
                D_0018EF94 = 6;
                gCardScreenPhase = 4;
                goto block_112;
            case 4:
                temp_v1_3 = *var_s2;
                if ((temp_v1_3 == 0xFFFFFF01) || (temp_v1_3 == 0xFFFFFF03)) {
                CardReadSlotSummary(var_s3, 0);
            } else {
                CardRowsDraw();
                CardDrawSaveName((s32 *) (((u8 *) gCardFileList) + (var_s6 * 0x3C)), &gCardFileList);
            }
                gCardScreenPhase += 1;
                goto block_112;
            case 5:
                gCardScreenPhase = 0;
                goto block_112;
            case 6:
                CardShowMessage();
                if (CardLoadSlot(var_s3, var_s6) == 0) {
                D_0018EF94 = 3;
                D_0018EF98 = 1;
                gCardScreenPhase = 1;
            } else {
                CardDrawKindMessage(2);
                *var_s2 = 2;
                gCardScreenPhase = 5;
                block_70:
                var_a1 = &titleCardTextTexList;
                goto block_71;
            }
                goto block_112;
            case 7:
                gCardScreenPhase = 1;
                CardShowMessage();
                CardDrawPortLabel(var_s3);
                CardClosePort(temp_s3_3);
                CardStartMount(var_s3);
                goto block_112;
            default:
                D_0018EF94 = 0x4;
                if ((gTitleDebugMenu == 1) && ((*((s32 *) (((u8 *) titlePad) + 8))) & 0x200)) {
                temp_v1_4 = gCardListTop;
                var_s1 = temp_v1_4;
                var_s2_2 = (s32 *) (((u8 *) gCardFileList) + (temp_v1_4 * 0x3C));
                if (1 != 0) {
                    do {
                        temp_a0_3 = (var_s1 - (gCardListTop - 3)) | 0x20000;
                        var_s1 += 1;
                        D_00100810(temp_a0_3, STR_0018CDE0, *var_s2_2);
                        var_s2_2 += 0xf;
                    }
                    while (var_s1 < (gCardListTop + 6));
                }
                var_s2 = gCardFileList;
            }
                if (((u32) ((*var_s2) - 1)) < 2U) {
                if ((*((s32 *) (((u8 *) titlePad) + 0x10))) & 2) {
                    CardClosePort(temp_v1_4);
                    CardStartMount(var_s3);
                    gCardScreenPhase = 1;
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
                        gCardScreenPhase = temp_s0_2;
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
                    gCardScreenPhase = 1;
                    CardShowMessage();
                    TextDrawSjisProportional(D_0018C804, &titleCardTextTexList, 0xA, 0x200);
                    *D_00104010 = 0;
                } else {
                    block_72:
                    if (var_a1_2 == 0xE800) {
                        if (((*var_s2) != 0xFFFFFF01) && ((*var_s2) != 0xFFFFFF03)) {
                            temp_a0_4 = *((s32 *) (((u8 *) titlePad) + 0x10));
                            if (temp_a0_4 & 4) {
                                if ((*((s32 *) ((var_s6 * 0x3C) + ((u8 *) gCardFileList)))) == 0) {
                                    TextDrawSjisProportional(D_0018C808, &titleCardTextTexList, 0xA, 0x200);
                                    sp18 = 0xE810;
                                    SoundPlayEffect(0);
                                    D_00187B60 = -1;
                                } else {
                                    SoundPlayEffect(0);
                                }
                            } else {
                                if (temp_a0_4 & 0x20) {
                                    var_s6 += 1;
                                } else {
                                    var_s6 = (temp_a0_4 & 0x18) ? (var_s6 - 1) : (var_s6);
                                }
                                if (var_s6 < 0) {
                                    var_s6 = sp10 - 1;
                                    gCardListTop = (s32) (sp10 - 6);
                                    CardRowsDraw();
                                }
                                if (var_s6 >= sp10) {
                                    var_s6 = 0;
                                    gCardListTop = 0;
                                    CardRowsDraw();
                                }
                                var_v0_2 = var_s6 < gCardListTop;
                                if (var_s6 >= (gCardListTop + 6)) {
                                    gCardListTop = (s32) (gCardListTop + 1);
                                    CardRowsDraw();
                                    var_v0_2 = var_s6 < gCardListTop;
                                }
                                if (var_v0_2 != 0) {
                                    gCardListTop = (s32) (gCardListTop - 1);
                                    CardRowsDraw();
                                }
                                if ((*((s32 *) (((u8 *) titlePad) + 0x10))) & 0x30) {
                                    SoundPlayEffect(0);
                                    CardDrawSaveName((s32 *) (((u8 *) gCardFileList) + (var_s6 * 0x3C)));
                                }
                            }
                            goto block_95;
                        }
                        if ((*((s32 *) (((u8 *) titlePad) + 0x10))) & 0x34) {
                            SoundPlayEffect();
                            block_95:
                            if (!((*((s32 *) (((u8 *) titlePad) + 0x10))) & 0x34)) {
                                goto block_97;
                            }
                        } else {
                            block_97:
                            temp_a2 = *((s32 *) (((u8 *) titlePad) + 0x10));
                            if (temp_a2 & 2) {
                                SoundPlayEffect();
                                *D_00104010 = 0;
                                CardScreenClose();
                            } else {
                                temp_s3 = (temp_a2 & 0x10000) ? (var_s3 + 1) : (var_s3);
                                temp_s3_2 = (temp_a2 & 0x20000) ? (temp_s3 - 1) : (temp_s3);
                                temp_s3_3 = (temp_s3_2 <= (-1)) ? (1) : (temp_s3_2);
                                var_s3 = (temp_s3_3 >= 2) ? (0) : (temp_s3_3);
                                gCardPortShown = var_s3;
                                if (temp_a2 & 0x30000) {
                                    SoundPlayEffect();
                                    gCardScreenPhase = 7;
                                }
                            }
                        }
                    } else {
                        temp_v1_6 = *((s32 *) (((u8 *) titlePad) + 0x10));
                        if (temp_v1_6 & 0x40) {
                            sp14 = 0;
                            SoundPlayEffect();
                        } else
                            if (temp_v1_6 & 0x80) {
                            sp14 = 1;
                            SoundPlayEffect(var_a1);
                        } else
                            if (temp_v1_6 & 4) {
                            SoundPlayEffect();
                            if (sp14 == 0) {
                                gCardScreenPhase = 6;
                            } else {
                                TextDrawSjisProportional(D_0018C804, &titleCardTextTexList, 0xA, 0x200);
                            }
                            sp18 = 0xE800;
                        } else
                            if (temp_v1_6 & 2) {
                            TextDrawSjisProportional(D_0018C804, &titleCardTextTexList, 0xA, 0x200);
                            sp18 = 0xE800;
                            SoundPlayEffect();
                        }
                    }
                }
            }
                goto block_113;
        }
    }
}
