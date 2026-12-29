#include "common.h"
#include "slots.h"
#include "sys_vars.h"
#include "card.h"
#include "field_card.h"
#include "field_menu_state.h"
#include "field_pad.h"
#include "field_stream.h"

extern s32 gMenuCardStep;
extern s32 D_002372A4;
extern s32 gMenuCardSaveEmpty;
extern s32 D_002372AC;
extern s32 D_002372B0;
extern s32 D_002372B4;
extern u8 gMenuCardGaugeState;
extern s32 gMenuCardText[];
extern s32 D_0023875C;
extern u8 gMenuTextTexList[];
extern u16 gMenuPage;
extern s8 gDebugEnabled;
extern u8 gFieldMenuOpen;
extern s32 D_00246804;
extern s32 D_00246808;
extern s32 D_0024680C;

void MsgPlaySound(s32 sound);
void TextDrawSjisProportional(s32 text, void *window, s32 line, s32 flags);
void MenuScreenFade(s32 flag);
void MenuCardRowsDraw(void);
void MenuDrawCardMessage(s32 index);
void MenuCardBeepSet(s32 lit);
FieldStream *McGetWork(s32 port);
void SaveCardOpen(s32 port);
void SaveCardSwitchOut(s32 port);
void McUpdate(s32 port, s32 row);
s32 SaveMessageDraw(s32 value);
void SaveSlotRead(s32 port, s32 row);
s32 SaveStatusDraw(s32 which);
s32 SaveCardFormat(s32 port);
s32 SaveFileWriteStart(s32 port, s32 row);
s32 SaveFileRead(s32 port, s32 row);
s32 SaveFileAnalyze(void);
s32 McGetOperation(void);

/* the save page: reads the card's files a step at a time, then moves the cursor, asks and saves or formats */
void MenuCardPageUpdate(void) {
    u8 unused[16];
    CardDiskInfo *disk;
    s32 count;
    s32 oldTopRow;
    s32 answer;
    s32 oldPort;
    s32 port;
    s32 row;
    s32 lines;
    CardEntry *entry;
    FieldStream *info;

    port = gMenuState.card.port;
    oldTopRow = gMenuCardTopRow;
    count = CARD_SAVES;
    if (gDebugEnabled != 0) {
        count = CARD_DEBUG_SAVES;
    }
    oldPort = port;
    lines = (gMenuPage & 0xF) ? 2 : 6;
    entry = gMenuSaveList;
    answer = gMenuState.card.answer;
    D_002372A4 = port;
    row = gMenuState.card.row;
    info = McGetWork(port);
    if (D_0024680C >= 0xA8C) {
        SaveStatusDraw(3);
        TextDrawSjisProportional(D_0023875C, gMenuTextTexList, 6, 0x200);
        entry->state = 3;
        gMenuCardStep = 5;
        D_0024680C = 0;
        SaveCardSwitchOut(port);
    } else if (mcStat(port) != 0) {
        if (gMenuCardStep == 7) {
            gMenuCardStep = 1;
        }
        if (gMenuCardStep == 6) {
            gMenuCardStep = 1;
        }
        McUpdate(port, row);
        if (McGetOperation() == 6) {
            D_0024680C = 0;
        } else {
            D_0024680C++;
        }
    } else {
        if (D_00246808 == 7) {
            SaveCardSwitchOut(port);
            SaveCardOpen(port);
            if ((info->open != 1) || (info->value != 0)) {
                entry->state = 4;
                SaveStatusDraw(4);
                entry = gMenuSaveList;
                gMenuCardStep = 5;
            } else {
                D_002372AC = 0x78;
                D_002372B0 = 6;
            }
            D_00246808 = 0;
        }
        if (D_00246808 == 2) {
            if ((info->open != 1) || (info->value != 0)) {
                entry->state = 1;
                SaveStatusDraw(1);
                entry = gMenuSaveList;
                gMenuCardStep = 5;
            } else {
                if (gMenuCardSaveEmpty != 0) {
                    D_002372B0 = 5;
                } else {
                    D_002372B0 = 4;
                }
                D_002372AC = 0x78;
            }
            D_00246808 = 0;
        }
        if (gMenuCardStep == 1) {
            D_00246804 = 0;
            if ((D_00246808 == 2) && (info->open != 1)) {
                entry->state = 1;
                SaveStatusDraw(1);
                gMenuCardStep = 5;
            } else if ((D_00246808 == 7) && (info->open != 1)) {
                entry->state = 1;
                SaveStatusDraw(1);
                gMenuCardStep = 5;
            } else {
                s32 r = McGetOperation();
                if (r != 6) {
                    D_00246808 = r;
                }
            }
        } else if (gMenuCardStep == 2) {
            if (D_00246808 == 2) {
                if (D_00246804 < 2) {
                    if (McGetOperation() == 6) {
                        entry += row;
                        if (D_00246804 != 0) {
                            if (entry->state == 0) {
                                entry->state = SaveFileAnalyze();
                            }
                            SaveSlotRead(port, row);
                        }
                        if (D_00246804 == 0) {
                            entry->state = SaveFileRead(port, row);
                        }
                        D_00246804++;
                    }
                    if ((entry->state == CARD_ERR_NO_CARD) || (entry->state == CARD_ERR_DISCONNECTED)) {
                        u32 r = entry->state;
                        entry = gMenuSaveList;
                        gMenuCardStep = 3;
                        entry->state = r;
                    }
                } else {
                    gMenuCardStep = 3;
                }
            } else {
                if (D_00246804 == 0) {
                    if (D_002372B0 > 0) {
                        SaveMessageDraw(D_002372B0);
                        D_002372B0 = 0;
                        D_002372B4 = 0x3C;
                    } else {
                        SaveMessageDraw(0);
                    }
                    (*((void (**)(void *, s32, s32)) memsetSlot))(gMenuSaveList, 0,
                                                                  count * sizeof(CardEntry));
                }
                if (D_002372B4 != 0) {
                    D_002372B4--;
                }
                if ((count >= D_00246804) || (D_002372B4 != 0)) {
                    if (McGetOperation() == 6) {
                        if (D_00246804 != 0) {
                            entry += D_00246804 - 1;
                            if (entry->state == 0) {
                                entry->state = SaveFileAnalyze();
                            }
                            SaveSlotRead(port, D_00246804 - 1);
                            entry++;
                        }
                        if (D_00246804 < count) {
                            entry->state = SaveFileRead(port, D_00246804);
                        }
                        D_00246804++;
                    }
                    if ((entry->state == CARD_ERR_NO_CARD) || (entry->state == CARD_ERR_DISCONNECTED)) {
                        u32 r = entry->state;
                        entry = gMenuSaveList;
                        gMenuCardStep = 3;
                        entry->state = r;
                    }
                } else {
                    gMenuCardStep = 3;
                }
            }
        } else if (gMenuCardStep == 3) {
            D_00246808 = 6;
            gMenuCardStep = 4;
        } else if (gMenuCardStep == 4) {
            if ((entry->state == CARD_ERR_NO_CARD) || (entry->state == CARD_ERR_DISCONNECTED)) {
                SaveSlotRead(port, 0);
            } else {
                MenuCardRowsDraw();
            }
            gMenuCardStep++;
        } else if (gMenuCardStep == 5) {
            gMenuCardStep = 0;
        } else if (gMenuCardStep == 6) {
            gMenuCardStep = 1;
        } else if (gMenuCardStep == 7) {
            gMenuCardStep = 1;
        } else {
            D_00246808 = 6;
            gMenuCardGaugeState = 0;
            info = McGetWork(port);
            disk = (CardDiskInfo *) info->status;
            if (((((u32) (entry->state - 1)) < 2) || (entry->state == 4)) || (entry->state == 3)) {
                if (gFieldPad->pressed & PAD_B) {
                    SaveCardSwitchOut(port);
                    SaveCardOpen(port);
                    gMenuCardStep = 1;
                    SaveMessageDraw(0);
                    TextDrawSjisProportional(gMenuCardText[4], gMenuTextTexList, 6, 0x200);
                    if (gMenuPage == 0xE000) {
                        TextDrawSjisProportional(gMenuCardText[12], gMenuTextTexList, 0xB, 0x80);
                    } else {
                        TextDrawSjisProportional(gMenuCardText[13], gMenuTextTexList, 0xB, 0x80);
                    }
                }
            } else if ((entry->state != CARD_ERR_NO_CARD) && (info->open != 1)) {
                SaveCardSwitchOut(port);
                SaveCardOpen(port);
                gMenuCardStep = 1;
                gMenuPage &= 0xFFCD;
                SaveMessageDraw(0);
                TextDrawSjisProportional(gMenuCardText[4], gMenuTextTexList, 6, 0x200);
            } else if ((entry->state == CARD_ERR_NO_CARD) && (info->open == 1)) {
                SaveCardSwitchOut(port);
                SaveCardOpen(port);
                gMenuCardStep = 1;
                gMenuPage &= 0xFFCD;
                SaveMessageDraw(0);
                TextDrawSjisProportional(gMenuCardText[4], gMenuTextTexList, 6, 0x200);
            } else if (gMenuPage & 2) {
                if (gFieldPad->pressed & (PAD_A | PAD_B)) {
                    gMenuPage &= 0xFFFD;
                    MsgPlaySound(3);
                }
            } else if ((gMenuPage == 0xE000) || (gMenuPage == 0xE001)) {
                if (entry->state == CARD_ERR_DISCONNECTED) {
                    answer = 1;
                    gMenuPage = 0xE020;
                } else if ((entry->state != CARD_ERR_NO_CARD) && (entry->state != CARD_ERR_DISCONNECTED)) {
                    if (D_002372AC != 0) {
                        if ((D_002372AC == 1) || (gFieldPad->pressed != 0)) {
                            TextDrawSjisProportional(gMenuCardText[4], gMenuTextTexList, 6, 0x200);
                            D_002372AC = 0;
                        } else {
                            D_002372AC--;
                        }
                    }
                    if (gFieldPad->pressed & PAD_DOWN) {
                        row++;
                    } else if (gFieldPad->pressed & PAD_UP) {
                        row--;
                    } else if (gFieldPad->pressed & PAD_X) {
                        gMenuCardTopRow = row;
                        gMenuPage ^= 1;
                        lines = (gMenuPage & 0xF) ? 2 : 6;
                        if ((row + lines) >= count) {
                            gMenuCardTopRow = row - lines;
                            if ((row - lines) < 0) {
                                gMenuCardTopRow = 0;
                            }
                        }
                    }
                    if (row < 0) {
                        row = count - 1;
                        gMenuCardTopRow = count - lines;
                    }
                    if (row >= count) {
                        row = 0;
                        gMenuCardTopRow = 0;
                    }
                    if (row >= (gMenuCardTopRow + lines)) {
                        gMenuCardTopRow++;
                    }
                    if (row < gMenuCardTopRow) {
                        gMenuCardTopRow--;
                    }
                    if (oldTopRow != gMenuCardTopRow) {
                        MenuCardRowsDraw();
                    }
                    if (gFieldPad->pressed & (PAD_DOWN | PAD_UP)) {
                        MsgPlaySound(1);
                    } else if (gFieldPad->pressed & PAD_X) {
                    } else if (gFieldPad->pressed & PAD_A) {
                        if (gMenuSaveList[row].state == 0) {
                            answer = 1;
                            MsgPlaySound(2);
                            gMenuPage += 0x10;
                        } else if (disk->freeClusters < 0x82) {
                            SaveStatusDraw(5);
                            entry->state = 1;
                            gMenuCardStep = 5;
                            MsgPlaySound(4);
                        } else {
                            answer = 1;
                            MsgPlaySound(2);
                            gMenuPage += 0x10;
                        }
                    }
                } else if (gFieldPad->pressed & (PAD_DOWN | PAD_UP | PAD_A)) {
                    MsgPlaySound(4);
                }
                if (!(gFieldPad->pressed & (PAD_DOWN | PAD_UP | PAD_A))) {
                    if (gFieldPad->pressed & PAD_B) {
                        MsgPlaySound(2);
                        MenuCardBeepSet(0);
                        vmsLcdFrame = 0;
                        MenuScreenFade(1);
                        gFieldMenuOpen = 3;
                        gFieldPad->held = 0;
                        gFieldPad->pressed = 0;
                    } else if (gFieldPad->pressed & PAD_TRIGGER_R) {
                        port++;
                    } else if (gFieldPad->pressed & PAD_TRIGGER_L) {
                        port--;
                    }
                }
                if (port <= -1) {
                    port = 1;
                }
                if (port >= 2) {
                    port = 0;
                }
                D_002372A4 = port;
                if (gFieldPad->pressed & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
                    MsgPlaySound(1);
                    SaveCardSwitchOut(oldPort);
                    SaveCardOpen(port);
                    gMenuCardStep = 1;
                    MenuDrawCardMessage(port);
                    SaveMessageDraw(0);
                }
            } else if ((gMenuPage != 0xE020) && (gMenuPage != 0xE021)) {
                if (gFieldPad->pressed & PAD_LEFT) {
                    MsgPlaySound(1);
                    answer = 0;
                } else if (gFieldPad->pressed & PAD_RIGHT) {
                    answer = 1;
                    MsgPlaySound(1);
                } else if (gFieldPad->pressed & PAD_A) {
                    MsgPlaySound(2);
                    if (answer == 0) {
                        if (SaveFileWriteStart(port, row) == 0) {
                            SaveMessageDraw(1);
                            gMenuCardStep = 6;
                            gMenuCardGaugeState = 1;
                            D_00246808 = 2;
                        } else {
                            SaveStatusDraw(1);
                            entry = gMenuSaveList;
                            entry->state = 1;
                            gMenuCardStep = 5;
                        }
                    }
                    gMenuPage -= 0x10;
                } else if (gFieldPad->pressed & PAD_B) {
                    MsgPlaySound(3);
                    gMenuPage -= 0x10;
                }
            } else {
                if (gFieldPad->pressed & PAD_LEFT) {
                    MsgPlaySound(1);
                    answer = 0;
                } else if (gFieldPad->pressed & PAD_RIGHT) {
                    answer = 1;
                    MsgPlaySound(1);
                } else if (gFieldPad->pressed & PAD_A) {
                    MsgPlaySound(2);
                    if (answer == 0) {
                        if (SaveCardFormat(port) == 0) {
                            SaveMessageDraw(3);
                            gMenuCardGaugeState = 1;
                            D_00246808 = 7;
                            gMenuCardStep = 7;
                        } else {
                            SaveStatusDraw(1);
                            entry = gMenuSaveList;
                            entry->state = 1;
                            gMenuCardStep = 5;
                        }
                    } else {
                        SaveCardSwitchOut(port);
                        SaveCardOpen(port);
                        gMenuCardStep = 1;
                        MenuDrawCardMessage(port);
                        SaveMessageDraw(0);
                    }
                    gMenuPage -= 0x20;
                } else if (gFieldPad->pressed & PAD_B) {
                    MsgPlaySound(2);
                    MenuCardBeepSet(0);
                    vmsLcdFrame = 0;
                    MenuScreenFade(1);
                    gFieldMenuOpen = 3;
                    gFieldPad->held = 0;
                    gFieldPad->pressed = 0;
                } else if (gFieldPad->pressed & PAD_TRIGGER_R) {
                    port++;
                } else if (gFieldPad->pressed & PAD_TRIGGER_L) {
                    port--;
                }
                if (port <= -1) {
                    port = 1;
                }
                if (port >= 2) {
                    port = 0;
                }
                D_002372A4 = port;
                if (gFieldPad->pressed & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
                    MsgPlaySound(1);
                    SaveCardSwitchOut(oldPort);
                    SaveCardOpen(port);
                    gMenuCardStep = 1;
                    MenuDrawCardMessage(port);
                    SaveMessageDraw(0);
                    gMenuPage -= 0x20;
                }
            }
        }
        gMenuState.card.answer = answer;
        gMenuState.card.row = row;
        gMenuState.card.port = port;
        McUpdate(port, row);
        if (McGetOperation() == 6) {
            D_0024680C = 0;
        } else {
            D_0024680C++;
        }
        if (gMenuCardStep != 0) {
            if (vmsLcdFrame == 0) {
                vmsLcdFrame = 3;
            }
        } else if ((u32) vmsLcdFrame >= 3) {
            vmsLcdFrame = 0;
        }
    }
}
