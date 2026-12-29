#include "common.h"
#include "title_menu.h"
#include "slots.h"

/* The save file screen's update. */

typedef struct {
    u32 kind;
    u8 pad4[0x38];
} Record;

typedef struct {
    s32 line;
    s32 no;
    s32 port;
} Cursor;

typedef struct {
    u8 pad0[0x4C];
    s32 unk4C;
} CardPort;

extern CardPort *CardGetPort(s32 port);
extern void CardUpdate(s32 port, s32 line);
extern s32 CardGetState(void);
extern s32 CardAnalyzeSaveSize(void);
extern s32 CardLoadSlot(s32 port, s32 file);
extern s32 CardShowMessage(s32 kind);
extern void CardSetSaveData(s32 data);
extern void CardClosePort(s32 port);
extern void CardStartMount(s32 port);
extern s32 FadeBegin(s32 mode);
extern s32 SoundPlayEffect(s32 sound);
extern void CardReadSlotSummary(s32 port, s32 file);
extern s32 CardDrawKindMessage(s32 kind);
extern void CardScreenClose(void);
extern void CardDrawSaveName(Record *record);
extern void CardDrawPortLabel(s32 port);
extern void CardRowsDraw(void);
extern void TextDrawSjisProportional(s32 text, void *window, s32 size, s32 width);

extern s32 gCardPortShown;
extern s32 gCardMessageRows;
extern s8 gTitleFading;
extern s32 gTitleResult;
extern Pad *titlePad;
extern s32 D_00187B60;
extern s32 D_00187B64;
extern s32 D_00187B6C;
extern s32 gTitleDebugMenu;
extern u8 titleCardTextTexList[];
extern Cursor D_00187C70;
extern s32 gCardScreenPhase;
extern Record *gCardFileList;
extern s32 gCardSaveContents;
extern s32 D_0018C804;
extern s32 D_0018C808;
extern s32 D_0018C83C;
extern char D_0018CDE0[];
extern s32 D_0018EF94;
extern s32 D_0018EF98;
extern s32 gCardListTop;

void CardPageUpdate(void) {
    Cursor unused;
    s32 rows = 6;
    s32 count = 10;
    s32 port;
    s32 line;
    s32 no;
    s32 mode;
    Record *record;
    CardPort *card;
    s32 state;
    s32 i;

    if (gTitleDebugMenu != 0) {
        count = 23;
    }
    record = gCardFileList;
    line = D_00187C70.line;
    no = D_00187C70.no;
    port = D_00187C70.port;
    mode = D_00187B64;
    gCardPortShown = port;
    card = CardGetPort(port);
    if (mcStat(port) != 0) {
        CardUpdate(port, line);
        return;
    }
    state = gCardScreenPhase;
    if (state == 1) {
        D_00187B6C = 0;
        if (D_0018EF94 == 3 && card->unk4C != 1) {
            CardDrawKindMessage(2);
            record->kind = 2;
            gCardScreenPhase = 5;
            D_0018EF98 = 0;
        } else {
            s32 now = CardGetState();

            if (now != 6) {
                D_0018EF94 = now;
            }
        }
    } else if (state == 2) {
        if (D_0018EF98 == 0) {
            if (D_00187B6C == 0) {
                CardShowMessage(0);
                (*(void (**)(void *, s32, s32))memsetSlot)(gCardFileList, 0, count * sizeof(Record));
            }
            if (D_00187B6C <= count) {
                if (CardGetState() == 6) {
                    if (D_00187B6C != 0) {
                        record += D_00187B6C - 1;
                        if (record->kind == 0) {
                            record->kind = CardAnalyzeSaveSize();
                        } else {
                            CardAnalyzeSaveSize();
                        }
                        CardReadSlotSummary(port, D_00187B6C - 1);
                        record++;
                    }
                    if (D_00187B6C < count) {
                        record->kind = CardLoadSlot(port, D_00187B6C);
                    }
                    D_00187B6C++;
                }
                if (record->kind == 0xFFFFFF01 || record->kind == 0xFFFFFF03) {
                    s32 kind = record->kind;

                    record = gCardFileList;
                    gCardScreenPhase = 3;
                    record->kind = kind;
                    *(*(u32 **)0x104010) = 0;
                }
            } else {
                gCardScreenPhase = 3;
            }
        } else if (CardAnalyzeSaveSize() == 0) {
            if (D_00187B60 < 0) {
                TextDrawSjisProportional(D_0018C83C, titleCardTextTexList, 4, 0x200);
                gCardMessageRows = 1;
                D_00187B60 = 60;
            } else if (D_00187B60 != 0) {
                D_00187B60--;
            } else {
                CardSetSaveData(gCardSaveContents);
                gCardScreenPhase = 1;
                gTitleFading = -1;
                gTitleResult = 0x10000;
                FadeBegin(1);
                CardScreenClose();
            }
            return;
        } else {
            CardDrawKindMessage(2);
            record = gCardFileList;
            record->kind = 2;
            gCardScreenPhase = 5;
            D_0018EF98 = 0;
            TextDrawSjisProportional(D_0018C804, titleCardTextTexList, 10, 0x200);
        }
    } else if (state == 3) {
        D_0018EF94 = 6;
        gCardScreenPhase = 4;
    } else if (state == 4) {
        if (record->kind == 0xFFFFFF01 || record->kind == 0xFFFFFF03) {
            CardReadSlotSummary(port, 0);
        } else {
            CardRowsDraw();
            CardDrawSaveName(&gCardFileList[line]);
        }
        gCardScreenPhase++;
    } else if (state == 5) {
        gCardScreenPhase = 0;
    } else if (state == 6) {
        CardShowMessage(2);
        if (CardLoadSlot(port, line) == 0) {
            D_0018EF98 = 1;
            D_0018EF94 = 3;
            gCardScreenPhase = 1;
        } else {
            CardDrawKindMessage(2);
            record->kind = 2;
            gCardScreenPhase = 5;
            TextDrawSjisProportional(D_0018C804, titleCardTextTexList, 10, 0x200);
        }
    } else if (state == 7) {
        gCardScreenPhase = 1;
        CardShowMessage(0);
        CardDrawPortLabel(port);
        CardClosePort(port);
        CardStartMount(port);
    } else {
        D_0018EF94 = 6;
        if (gTitleDebugMenu == 1 && (titlePad->held & 0x200)) {
            record = gCardFileList;
            record += gCardListTop;
            for (i = gCardListTop; i < gCardListTop + rows; i++, record++) {
                s32 above = gCardListTop - 3;

                (*(void (**)(s32, char *, s32))njPrintSlot)((i - above) | 0x20000, D_0018CDE0, record->kind);
            }
            record = gCardFileList;
        }
        if (record->kind == 1 || record->kind == 2) {
            if (titlePad->pressed & 2) {
                CardClosePort(port);
                CardStartMount(port);
                gCardScreenPhase = 1;
                CardShowMessage(0);
            }
        } else if (record->kind != 0xFFFFFF01 && card->unk4C == 0) {
            mode = 0xE800;
            CardClosePort(port);
            CardStartMount(port);
            gCardScreenPhase = 1;
            CardShowMessage(0);
            TextDrawSjisProportional(D_0018C804, titleCardTextTexList, 10, 0x200);
            *(*(u32 **)0x104010) = 0;
        } else if (record->kind == 0xFFFFFF01 && card->unk4C == 1) {
            mode = 0xE800;
            CardClosePort(port);
            CardStartMount(port);
            gCardScreenPhase = 1;
            CardShowMessage(0);
            TextDrawSjisProportional(D_0018C804, titleCardTextTexList, 10, 0x200);
        } else if (mode == 0xE800) {
            if (record->kind != 0xFFFFFF01 && record->kind != 0xFFFFFF03) {
                if (titlePad->pressed & 4) {
                    if (gCardFileList[line].kind == 0) {
                        TextDrawSjisProportional(D_0018C808, titleCardTextTexList, 10, 0x200);
                        mode = 0xE810;
                        SoundPlayEffect(2);
                        D_00187B60 = -1;
                    } else {
                        SoundPlayEffect(4);
                    }
                } else {
                    if (titlePad->pressed & 0x20) {
                        line++;
                    } else if (titlePad->pressed & 0x10) {
                        line--;
                    }
                    if (line < 0) {
                        line = count - 1;
                        gCardListTop = count - rows;
                        CardRowsDraw();
                    }
                    if (line >= count) {
                        line = 0;
                        gCardListTop = 0;
                        CardRowsDraw();
                    }
                    if (line >= gCardListTop + rows) {
                        gCardListTop++;
                        CardRowsDraw();
                    }
                    if (line < gCardListTop) {
                        gCardListTop--;
                        CardRowsDraw();
                    }
                    if (titlePad->pressed & 0x30) {
                        SoundPlayEffect(1);
                        CardDrawSaveName(&gCardFileList[line]);
                    }
                }
            } else if (titlePad->pressed & 0x34) {
                SoundPlayEffect(4);
            }
            if (!(titlePad->pressed & 0x34)) {
                if (titlePad->pressed & 2) {
                    SoundPlayEffect(3);
                    *(*(u32 **)0x104010) = 0;
                    CardScreenClose();
                } else {
                    if (titlePad->pressed & 0x10000) {
                        port++;
                    }
                    if (titlePad->pressed & 0x20000) {
                        port--;
                    }
                    if (port < 0) {
                        port = 1;
                    }
                    if (port > 1) {
                        port = 0;
                    }
                    gCardPortShown = port;
                    if (titlePad->pressed & 0x30000) {
                        SoundPlayEffect(1);
                        gCardScreenPhase = 7;
                    }
                }
            }
        } else {
            if (titlePad->pressed & 0x40) {
                SoundPlayEffect(1);
                no = 0;
            } else if (titlePad->pressed & 0x80) {
                no = 1;
                SoundPlayEffect(1);
            } else if (titlePad->pressed & 4) {
                SoundPlayEffect(2);
                if (no == 0) {
                    gCardScreenPhase = 6;
                } else {
                    TextDrawSjisProportional(D_0018C804, titleCardTextTexList, 10, 0x200);
                }
                mode = 0xE800;
            } else if (titlePad->pressed & 2) {
                TextDrawSjisProportional(D_0018C804, titleCardTextTexList, 10, 0x200);
                mode = 0xE800;
                SoundPlayEffect(3);
            }
        }
    }
    D_00187C70.line = line;
    D_00187B64 = mode;
    D_00187C70.no = no;
    D_00187C70.port = port;
    gCardPortShown = port;
    CardUpdate(port, line);
    if (gCardScreenPhase != 0) {
        if (*(*(u32 **)0x104010) == 0) {
            *(*(u32 **)0x104010) = 3;
        }
    } else if (*(*(u32 **)0x104010) >= 3) {
        *(*(u32 **)0x104010) = 0;
    }
}
