/*
 * The menu's memory card and tutorial pages.
 */
#include "common.h"
#include "field_card.h"
#include "slots.h"
#include "sys_vars.h"
#include "card.h"
#include "field_menu_state.h"
#include "field_pad.h"
#include "field_stream.h"
#include "field_debug.h"
#include "field_menu.h"

#define PAD_BUTTONS (PAD_A | PAD_B | PAD_X | PAD_Y)
#define PAD_DIRECTIONS (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT)

typedef struct {
    u8 pad0[0x4C];
    s32 unk4C;
} CardInfo;

typedef struct {
    u16 buttons;     /* buttons a script has turned off */
    u16 directions;
    u16 screen;
    s8 slot[4];      /* the rows a script allows */
    s8 row[4];
} Allowed;

extern s32 gMenuCardStep;
extern s32 gMenuCardPort;
extern s32 gMenuCardSaveEmpty;
extern s32 gMenuCardMessageTimer;
extern s32 gMenuCardMessage;
extern s32 gMenuCardMessageDelay;
extern u8 gMenuCardGaugeState;
extern s32 gMenuCardText[];
extern s32 gMenuCardTimeoutText;
extern u8 gMenuTextTexList[];
extern u16 gMenuPage;
extern s8 gDebugEnabled;
extern u8 gFieldMenuOpen;
extern s32 gMenuCardReadIndex;
extern s32 gMenuCardOperation;
extern s32 gMenuCardWaitFrames;
extern void *gMenuEntryLists;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern s32 gSaveImageData;
extern u8 gMsgBoxFlags;
extern u8 gMsgWindow;
/* gMenuState by screen: indexing it as words changes the code */
extern s32 gMenuStateRows[][6] __asm__("gMenuState");
extern Allowed gMenuTutorialAllowed;

void SaveRowTextDraw(s32 id, s32 slot);
void MsgPlaySound(s32 sound);
void TextDrawSjisProportional(s32 text, void *window, s32 line, s32 flags);
void MenuScreenFade(s32 flag);
void MenuDrawCardMessage(s32 index);
void MenuCardBeepSet(s32 lit);
FieldStream *McGetWork(s32 slot);
void SaveCardOpen(s32 port);
void SaveCardSwitchOut(s32 port);
void McUpdate(s32 port, s32 file);
s32 SaveMessageDraw(s32 value);
void SaveSlotRead(s32 port, s32 file);
s32 SaveStatusDraw(s32 which);
s32 SaveCardFormat(s32 port);
s32 SaveFileWriteStart(s32 port, s32 row);
s32 SaveFileRead(s32 port, s32 file);
s32 SaveFileAnalyze(void);
s32 McGetOperation(void);
void FieldHeapFree(void *p);
void MenuOpenFlagsClear(void);
void MenuFreeTextures(s32 value);
void MenuDrawEntryName(u8 *entry);
void MenuBuildPartyOrder(void);
void SaveCardClose(s32 page);
void SaveGameApply(s32 value);
s32 PartyAddMember(s32 id);
s32 FieldPartyRemove(s32 id);
s32 EvtScnrFlagGet(s32 flag);
void EvtScnrFlagSet(s32 flag, s32 value);

void MenuCardRowsDraw(void);

/* draws the six rows of the save list that are on screen */
void MenuCardRowsDraw(void) {
    CardSummary *entry;
    s32 slot;
    s32 i;

    entry = gMenuSaveList;
    entry += gMenuCardTopRow;
    for (i = gMenuCardTopRow, slot = 0; i < gMenuCardTopRow + CARD_PAGE_ROWS; i++, entry++, slot++) {
        switch ((s32)entry->state) {
        case 0:
            SaveRowTextDraw(i, slot);
            break;
        case -0xFB:
            SaveRowTextDraw(i + 0x3000, slot);
            break;
        case -0xBF:
            SaveRowTextDraw(i + 0x5000, slot);
            break;
        case -0xF9:
        case -0xF5:
            SaveRowTextDraw(i + 0x4000, slot);
            break;
        default:
            SaveRowTextDraw(i + 0x5000, slot);
            break;
        }
    }
}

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
    CardSummary *entry;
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
    gMenuCardPort = port;
    row = gMenuState.card.row;
    info = McGetWork(port);
    if (gMenuCardWaitFrames >= 0xA8C) {
        SaveStatusDraw(3);
        TextDrawSjisProportional(gMenuCardTimeoutText, gMenuTextTexList, 6, 0x200);
        entry->state = 3;
        gMenuCardStep = 5;
        gMenuCardWaitFrames = 0;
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
            gMenuCardWaitFrames = 0;
        } else {
            gMenuCardWaitFrames++;
        }
    } else {
        if (gMenuCardOperation == 7) {
            SaveCardSwitchOut(port);
            SaveCardOpen(port);
            if ((info->open != 1) || (info->value != 0)) {
                entry->state = 4;
                SaveStatusDraw(4);
                entry = gMenuSaveList;
                gMenuCardStep = 5;
            } else {
                gMenuCardMessageTimer = 0x78;
                gMenuCardMessage = 6;
            }
            gMenuCardOperation = 0;
        }
        if (gMenuCardOperation == 2) {
            if ((info->open != 1) || (info->value != 0)) {
                entry->state = 1;
                SaveStatusDraw(1);
                entry = gMenuSaveList;
                gMenuCardStep = 5;
            } else {
                if (gMenuCardSaveEmpty != 0) {
                    gMenuCardMessage = 5;
                } else {
                    gMenuCardMessage = 4;
                }
                gMenuCardMessageTimer = 0x78;
            }
            gMenuCardOperation = 0;
        }
        if (gMenuCardStep == 1) {
            gMenuCardReadIndex = 0;
            if ((gMenuCardOperation == 2) && (info->open != 1)) {
                entry->state = 1;
                SaveStatusDraw(1);
                gMenuCardStep = 5;
            } else if ((gMenuCardOperation == 7) && (info->open != 1)) {
                entry->state = 1;
                SaveStatusDraw(1);
                gMenuCardStep = 5;
            } else {
                s32 r = McGetOperation();
                if (r != 6) {
                    gMenuCardOperation = r;
                }
            }
        } else if (gMenuCardStep == 2) {
            if (gMenuCardOperation == 2) {
                if (gMenuCardReadIndex < 2) {
                    if (McGetOperation() == 6) {
                        entry += row;
                        if (gMenuCardReadIndex != 0) {
                            if (entry->state == 0) {
                                entry->state = SaveFileAnalyze();
                            }
                            SaveSlotRead(port, row);
                        }
                        if (gMenuCardReadIndex == 0) {
                            entry->state = SaveFileRead(port, row);
                        }
                        gMenuCardReadIndex++;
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
                if (gMenuCardReadIndex == 0) {
                    if (gMenuCardMessage > 0) {
                        SaveMessageDraw(gMenuCardMessage);
                        gMenuCardMessage = 0;
                        gMenuCardMessageDelay = 0x3C;
                    } else {
                        SaveMessageDraw(0);
                    }
                    (*((void (**)(void *, s32, s32)) memsetSlot))(gMenuSaveList, 0,
                                                                  count * sizeof(CardSummary));
                }
                if (gMenuCardMessageDelay != 0) {
                    gMenuCardMessageDelay--;
                }
                if ((count >= gMenuCardReadIndex) || (gMenuCardMessageDelay != 0)) {
                    if (McGetOperation() == 6) {
                        if (gMenuCardReadIndex != 0) {
                            entry += gMenuCardReadIndex - 1;
                            if (entry->state == 0) {
                                entry->state = SaveFileAnalyze();
                            }
                            SaveSlotRead(port, gMenuCardReadIndex - 1);
                            entry++;
                        }
                        if (gMenuCardReadIndex < count) {
                            entry->state = SaveFileRead(port, gMenuCardReadIndex);
                        }
                        gMenuCardReadIndex++;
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
            gMenuCardOperation = 6;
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
            gMenuCardOperation = 6;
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
                    if (gMenuCardMessageTimer != 0) {
                        if ((gMenuCardMessageTimer == 1) || (gFieldPad->pressed != 0)) {
                            TextDrawSjisProportional(gMenuCardText[4], gMenuTextTexList, 6, 0x200);
                            gMenuCardMessageTimer = 0;
                        } else {
                            gMenuCardMessageTimer--;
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
                gMenuCardPort = port;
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
                            gMenuCardOperation = 2;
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
                            gMenuCardOperation = 7;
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
                gMenuCardPort = port;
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
            gMenuCardWaitFrames = 0;
        } else {
            gMenuCardWaitFrames++;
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

/* cursor handling of the load screen: the save list, then the confirmation */
void MenuCardListInput(void) {
    s32 unused[4];
    s32 page = gMenuState.card.port;
    s32 count = gDebugEnabled ? 0x17 : 0xA;
    CardSummary *entry = gMenuSaveList;
    s32 answer = gMenuState.card.answer;
    s32 row = gMenuState.card.row;
    s32 oldPage = page;
    CardInfo *info = McGetWork(page);
    s32 i;
    void *heap;

    switch (gMenuCardStep) {
        case 1:
            break;
        case 2:
            (*(void (**)(void *, s32, s32))memsetSlot)(gMenuSaveList, 0, count * sizeof(CardSummary));
            for (i = 0; i < count; i++) {
                SaveSlotRead(page, i);
                if ((entry->state == 0xFFFFFF01) || (entry->state == 0xFFFFFF03)) {
                    gMenuCardStep = 0;
                    MenuDrawEntryName((u8 *)&gMenuSaveList[row]);
                    return;
                }
                entry++;
            }
            MenuCardRowsDraw();
            MenuDrawEntryName((u8 *)&gMenuSaveList[row]);
            gMenuCardStep = 0;
            break;
        default:
            if ((entry->state != 0xFFFFFF01) && (info->unk4C != 1)) {
                gMenuCardStep = 1;
            }
            if (gMenuPage == 0xE800) {
                if (gFieldPad->pressed & PAD_DOWN) {
                    row++;
                }
                if (gFieldPad->pressed & PAD_TRIGGER_R) {
                    page++;
                }
                if (gFieldPad->pressed & PAD_UP) {
                    row--;
                }
                if (gFieldPad->pressed & PAD_TRIGGER_L) {
                    page--;
                }
                if (row < 0) {
                    gMenuCardTopRow = count - CARD_PAGE_ROWS;
                    row = count - 1;
                    MenuCardRowsDraw();
                }
                if (row >= count) {
                    row = 0;
                    gMenuCardTopRow = 0;
                    MenuCardRowsDraw();
                }
                if (page < 0) {
                    page = 1;
                }
                if (page >= 2) {
                    page = 0;
                }
                if (row >= (gMenuCardTopRow + CARD_PAGE_ROWS)) {
                    gMenuCardTopRow++;
                    MenuCardRowsDraw();
                }
                if (row < gMenuCardTopRow) {
                    gMenuCardTopRow--;
                    MenuCardRowsDraw();
                }
                if (gFieldPad->pressed & (PAD_UP | PAD_DOWN)) {
                    MsgPlaySound(1);
                    MenuDrawEntryName((u8 *)&gMenuSaveList[row]);
                }
                if (gFieldPad->pressed & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
                    MsgPlaySound(1);
                    SaveCardSwitchOut(oldPage);
                    SaveCardOpen(page);
                    gMenuCardStep = 1;
                }
                if (gFieldPad->pressed & PAD_A) {
                    if (gMenuSaveList[row].state == 0) {
                        MsgPlaySound(2);
                        gMenuPage = 0xE810;
                    } else {
                        MsgPlaySound(4);
                    }
                }
                if (gFieldPad->pressed & PAD_B) {
                    MsgPlaySound(3);
                    SaveCardClose(oldPage);
                    MenuOpenFlagsClear();
                    MenuScreenFade(1);
                    gFieldMenuOpen = 3;
                    gFieldPad->held = 0;
                    gFieldPad->pressed = 0;
                }
            } else {
                if (gFieldPad->pressed & PAD_LEFT) {
                    MsgPlaySound(1);
                    answer = 0;
                }
                if (gFieldPad->pressed & PAD_RIGHT) {
                    MsgPlaySound(1);
                    answer = 1;
                }
                if (gFieldPad->pressed & PAD_A) {
                    MsgPlaySound(2);
                    if (answer == 0) {
                        MenuBuildPartyOrder();
                        for (i = 0; i < gMenuMemberCount; i++) {
                            FieldPartyRemove(gMenuMembers[i]);
                        }
                        SaveFileRead(page, row);
                        while (mcStat(page) != 0) {
                        }
                        SaveFileAnalyze();
                        SaveGameApply(gSaveImageData);
                        gMenuCardStep = 1;
                        SaveCardClose(page);
                        MenuOpenFlagsClear();
                        MenuFreeTextures(1);
                        heap = gMenuEntryLists;
                        gFieldMenuOpen = 0;
                        FieldHeapFree(heap);
                        MenuBuildPartyOrder();
                        for (i = 0; i < gMenuMemberCount; i++) {
                            PartyAddMember(gMenuMembers[i]);
                        }
                    }
                    gMenuPage = 0xE800;
                }
                if (gFieldPad->pressed & PAD_B) {
                    MsgPlaySound(3);
                    gMenuPage = 0xE800;
                }
            }
            break;
    }
    gMenuState.card.answer = answer;
    gMenuState.card.row = row;
    gMenuState.card.port = page;
    McUpdate(page, row);
}

/* Removes from this frame's buttons those that the running script does not
 * allow, and forgets the script's marks once the allowed one is used. */
void MenuTutorialFilterInput(void) {
    u32 buttons = gFieldPad->pressed;
    s32 i;

    if (buttons & PAD_BUTTONS) {
        gFieldPad->pressed = buttons & PAD_BUTTONS;
        if (buttons & PAD_A) {
            gFieldPad->pressed = buttons & PAD_A;
        } else if (buttons & PAD_B) {
            gFieldPad->pressed = buttons & PAD_B;
        } else if (buttons & PAD_Y) {
            gFieldPad->pressed = buttons & PAD_Y;
        } else if (buttons & PAD_X) {
            gFieldPad->pressed = buttons & PAD_X;
        }
    } else if (buttons & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
        if (buttons & PAD_TRIGGER_L) {
            gFieldPad->pressed = buttons & PAD_TRIGGER_L;
        } else if (buttons & PAD_X) {
            gFieldPad->pressed = buttons & PAD_X;
        }
    } else {
        gFieldPad->pressed = buttons & PAD_DIRECTIONS;
    }
    if (EvtScnrFlagGet(0x8DF) != 0 && gFieldPad->pressed != 0) {
        gFieldPad->pressed &= ~PAD_B;
        EvtScnrFlagSet(0x8DB, 0);
        EvtScnrFlagSet(0x8DA, 0);
        if (gMsgWindow == 1 || (gMsgBoxFlags & 4)) {
            gFieldPad->pressed = 0;
            return;
        }
        if (EvtScnrFlagGet(0x8DE) != 0) {
            s32 mask;

            EvtScnrFlagSet(0x8DB, 0);
            mask = gMenuTutorialAllowed.buttons | ((gMenuTutorialAllowed.directions & 0xF) << 8) | ((gMenuTutorialAllowed.directions & 0xF0) << 0xC);
            if (gFieldPad->pressed & mask) {
                gFieldPad->pressed &= ~mask;
                EvtScnrFlagSet(0x8DB, 1);
            }
        }
        if (EvtScnrFlagGet(0x8DD) != 0 && (gFieldPad->pressed & PAD_A)) {
            if (gMenuTutorialAllowed.screen == gMenuPage) {
                if (gMenuTutorialAllowed.screen == 0xFFFF) {
                    if (gMenuTutorialAllowed.row[0] == gMenuWheelPages[gMenuWheel.choice]) {
                        EvtScnrFlagSet(0x8DA, 1);
                        gFieldPad->pressed &= PAD_A;
                    } else {
                        EvtScnrFlagSet(0x8DB, 1);
                        EvtScnrFlagSet(0x8DA, 0);
                    }
                } else {
                    for (i = 0; i < 4; i++) {
                        if (gMenuTutorialAllowed.slot[i] != -1) {
                            if (gMenuStateRows[gMenuTutorialAllowed.screen >> 12][gMenuTutorialAllowed.slot[i]] == gMenuTutorialAllowed.row[i]) {
                                EvtScnrFlagSet(0x8DA, 1);
                            } else {
                                EvtScnrFlagSet(0x8DB, 1);
                                EvtScnrFlagSet(0x8DA, 0);
                                break;
                            }
                        }
                    }
                }
            } else {
                EvtScnrFlagSet(0x8DB, 1);
                EvtScnrFlagSet(0x8DA, 0);
            }
        }
        if (EvtScnrFlagGet(0x8DB) != 0) {
            gFieldPad->pressed &= ~PAD_A;
        }
        if (EvtScnrFlagGet(0x8DA) != 0) {
            for (i = 0; i < 4; i++) {
                gMenuTutorialAllowed.slot[i] = -1;
                gMenuTutorialAllowed.row[i] = -1;
            }
            EvtScnrFlagSet(0x8DD, 0);
        }
    }
}
