/* PARKED at score 2260: 3400: the memory card save and load screen; close in length, the slot and card-info registers are swapped and some state stores share tails differently */
#include "common.h"
#include "slots.h"

typedef struct  {
    u8 pad0[8];
    s32 held;
    u8 padC[4];
    s32 pressed;
} Pad;
typedef struct  {
    u8 pad0[0x26];
    u16 unk26;
} CardData;
typedef struct  {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x44];
    s32 unk4C;
} CardInfo;
typedef struct  {
    u32 result;
    u8 pad4[0x38];
} Slot;
extern s32 gMenuCardStep;
extern s32 D_002372A4;
extern s32 gMenuCardSaveEmpty;
extern s32 D_002372AC;
extern s32 D_002372B0;
extern s32 D_002372B4;
extern s32 gMenuState[];
extern u8 gMenuCardGaugeState;
extern s32 gMenuCardText[];
extern s32 D_0023875C;
extern u8 gMenuTextTexList[];
extern u16 gMenuPage;
extern s8 gDebugEnabled;
extern Slot *gMenuSaveList;
extern u8 gFieldMenuOpen;
extern Pad *gFieldPad;
extern s32 D_00246804;
extern s32 D_00246808;
extern s32 D_0024680C;
extern s32 gMenuCardTopRow;

void MsgPlaySound(s32 sound);
void TextDrawSjisProportional(s32 text, void *window, s32 line, s32 flags);
void MenuScreenFade(s32 flag);
void MenuCardRowsDraw();
void MenuDrawCardMessage(s32 index);
void MenuCardBeepSet(s32 lit);
CardInfo *McGetWork(s32 port);
void SaveCardOpen(s32 port);
void SaveCardSwitchOut(s32 port);
void McUpdate(s32 port, s32 row);
void SaveMessageDraw(s32 value);
void SaveSlotRead(s32 port, s32 row);
void SaveStatusDraw(s32 which);
s32 SaveCardFormat(s32 port);
s32 SaveFileWriteStart(s32 port, s32 row);
s32 SaveFileRead(s32 port, s32 row);
s32 SaveFileAnalyze(void);
s32 McGetOperation(void);

void MenuCardPageUpdate(void) {
    u8 unused[16];
    CardData *data;
    s32 count;
    s32 oldScroll;
    s32 sub;
    s32 oldPort;
    s32 port;
    s32 row;
    s32 lines;
    Slot *slots;
    CardInfo *info;
    port = gMenuState[0x32];
    oldScroll = gMenuCardTopRow;
    count = 10;
    if (gDebugEnabled != 0) {
        count = 0x17;
    }
    oldPort = port;
    lines = (gMenuPage & 0xF) ? (2) : (6);
    slots = gMenuSaveList;
    sub = gMenuState[0x31];
    D_002372A4 = port;
    row = gMenuState[0x30];
    info = McGetWork(port);
    if (D_0024680C >= 0xA8C) {
        SaveStatusDraw(3);
        TextDrawSjisProportional(D_0023875C, gMenuTextTexList, 6, 0x200);
        slots->result = 3;
        gMenuCardStep = 5;
        D_0024680C = 0;
        SaveCardSwitchOut(port);
        asm("");
    } else
        if (mcStat(port) != 0) {
        if (gMenuCardStep == 7) {
            gMenuCardStep = 1;
        }
        if (gMenuCardStep == 6) {
            gMenuCardStep = 1;
        }
        do {
        }
        while (0);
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
            if ((info->unk4C != 1) || (info->unk4 != 0)) {
                slots->result = 4;
                SaveStatusDraw(4);
                slots = gMenuSaveList;
                gMenuCardStep = 5;
            } else {
                D_002372AC = 0x78;
                D_002372B0 = 6;
            }
            D_00246808 = 0;
        }
        if (D_00246808 == 2) {
            if ((info->unk4C != 1) || (info->unk4 != 0)) {
                slots->result = 1;
                SaveStatusDraw(1);
                slots = gMenuSaveList;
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
            if ((D_00246808 == 2) && (info->unk4C != 1)) {
                slots->result = 1;
                SaveStatusDraw(1);
                gMenuCardStep = 5;
            } else
                if ((D_00246808 == 7) && (info->unk4C != 1)) {
                slots->result = 1;
                SaveStatusDraw(1);
                gMenuCardStep = 5;
            } else {
                s32 r = McGetOperation();
                if (r != 6) {
                    D_00246808 = r;
                }
            }
        } else
            if (gMenuCardStep == 2) {
            if (D_00246808 == 2) {
                if (D_00246804 < 2) {
                    do {
                        if (McGetOperation() == 6) {
                            slots += row;
                            if (D_00246804 != 0) {
                                if (slots->result == 0) {
                                    slots->result = SaveFileAnalyze();
                                }
                                SaveSlotRead(port, row);
                            }
                            if (D_00246804 == 0) {
                                slots->result = SaveFileRead(port, row);
                            }
                            D_00246804++;
                        }
                    }
                    while (0);
                    if ((slots->result == 0xFFFFFF01) || (slots->result == 0xFFFFFF03)) {
                        u32 r = slots->result;
                        slots = gMenuSaveList;
                        gMenuCardStep = 3;
                        slots->result = r;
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
                    (*((void (**)(void *, s32, s32)) memsetSlot))(gMenuSaveList, 0, count * 0x3C);
                }
                if (D_002372B4 != 0) {
                    D_002372B4--;
                }
                if ((count >= D_00246804) || (D_002372B4 != 0)) {
                    if (McGetOperation() == 6) {
                        if (D_00246804 != 0) {
                            slots += D_00246804 - 1;
                            if (slots->result == 0) {
                                slots->result = SaveFileAnalyze();
                            }
                            SaveSlotRead(port, D_00246804 - 1);
                            slots++;
                        }
                        if (D_00246804 < count) {
                            slots->result = SaveFileRead(port, D_00246804);
                        }
                        D_00246804++;
                    }
                    if ((slots->result == 0xFFFFFF01) || (slots->result == 0xFFFFFF03)) {
                        u32 r = slots->result;
                        slots = gMenuSaveList;
                        gMenuCardStep = 3;
                        slots->result = r;
                    }
                } else {
                    gMenuCardStep = 3;
                }
            }
        } else
            if (gMenuCardStep == 3) {
            D_00246808 = 6;
            gMenuCardStep = 4;
        } else
            if (gMenuCardStep == 4) {
            if ((slots->result == 0xFFFFFF01) || (slots->result == 0xFFFFFF03)) {
                SaveSlotRead(port, 0);
            } else {
                MenuCardRowsDraw();
            }
            gMenuCardStep++;
        } else
            if (gMenuCardStep == 5) {
            gMenuCardStep = 0;
        } else
            if (gMenuCardStep == 6) {
            gMenuCardStep = 1;
        } else
            if (gMenuCardStep == 7) {
            gMenuCardStep = 1;
        } else {
            D_00246808 = 6;
            gMenuCardGaugeState = 0;
            info = McGetWork(port);
            data = (CardData *) (((u8 *) info) + 0x14);
            if (((((u32) (slots->result - 1)) < 2) || (slots->result == 4)) || (slots->result == 3)) {
                if (gFieldPad->pressed & 2) {
                    SaveCardSwitchOut(port);
                    do {
                    }
                    while (0);
                    SaveCardOpen(port);
                    do {
                    }
                    while (0);
                    gMenuCardStep = 1;
                    SaveMessageDraw(0);
                    TextDrawSjisProportional(gMenuCardText[4], gMenuTextTexList, 6, 0x200);
                    TextDrawSjisProportional((gMenuPage != 0xE000) ? (gMenuCardText[13]) : (gMenuCardText[12]), gMenuTextTexList, 0xB, 0x80);
                }
            } else
                if ((slots->result != 0xFFFFFF01) && (info->unk4C != 1)) {
                SaveCardSwitchOut(port);
                SaveCardOpen(port);
                gMenuCardStep = 1;
                gMenuPage &= 0xFFCD;
                SaveMessageDraw(0);
                TextDrawSjisProportional(gMenuCardText[4], gMenuTextTexList, 6, 0x200);
            } else
                if ((slots->result == 0xFFFFFF01) && (info->unk4C == 1)) {
                SaveCardSwitchOut(port);
                SaveCardOpen(port);
                gMenuCardStep = 1;
                gMenuPage &= 0xFFCD;
                SaveMessageDraw(0);
                TextDrawSjisProportional(gMenuCardText[4], gMenuTextTexList, 6, 0x200);
            } else
                if (gMenuPage & 2) {
                if (gFieldPad->pressed & 6) {
                    gMenuPage &= 0xFFFD;
                    MsgPlaySound(3);
                }
            } else
                if ((gMenuPage == 0xE000) || (gMenuPage == 0xE001)) {
                if (slots->result == 0xFFFFFF03) {
                    sub = 1;
                    gMenuPage = 0xE020;
                } else
                    if ((slots->result != 0xFFFFFF01) && (slots->result != 0xFFFFFF03)) {
                    if (D_002372AC != 0) {
                        if ((D_002372AC == 1) || (gFieldPad->pressed != 0)) {
                            TextDrawSjisProportional(gMenuCardText[4], gMenuTextTexList, 6, 0x200);
                            D_002372AC = 0;
                        } else {
                            D_002372AC--;
                        }
                    }
                    if (gFieldPad->pressed & 0x20) {
                        row++;
                    } else
                        if (gFieldPad->pressed & 0x10) {
                        row--;
                    } else
                        if (gFieldPad->pressed & 0x400) {
                        gMenuCardTopRow = row;
                        gMenuPage ^= 1;
                        lines = (gMenuPage & 0xF) ? (2) : (6);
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
                    do {
                    }
                    while (0);
                    if (oldScroll != gMenuCardTopRow) {
                        MenuCardRowsDraw();
                    }
                    if (gFieldPad->pressed & 0x30) {
                        MsgPlaySound(1);
                    } else
                        if ((!(gFieldPad->pressed & 0x400)) && (gFieldPad->pressed & 4)) {
                        if ((gMenuSaveList[row].result != 0) && (data->unk26 < 0x82)) {
                            SaveStatusDraw(5);
                            do {
                            }
                            while (0);
                            gMenuCardStep = 5;
                            slots->result = 1;
                            MsgPlaySound(4);
                        } else {
                            sub = 1;
                            MsgPlaySound(2);
                            gMenuPage += 0x10;
                        }
                    }
                } else
                    if (gFieldPad->pressed & 0x34) {
                    MsgPlaySound(4);
                }
                if (!(gFieldPad->pressed & 0x34)) {
                    if (gFieldPad->pressed & 2) {
                        do {
                            MsgPlaySound(2);
                            MenuCardBeepSet(0);
                            *(*((s32 **) 0x104010)) = 0;
                            MenuScreenFade(1);
                            gFieldMenuOpen = 3;
                            gFieldPad->pressed = 0;
                            gFieldPad->held = 0;
                        }
                        while (0);
                    } else
                        if (gFieldPad->pressed & 0x10000) {
                        port++;
                    } else
                        if (gFieldPad->pressed & 0x20000) {
                        port--;
                    }
                }
                if (port <= (-1)) {
                    port = 1;
                }
                if (port >= 2) {
                    port = 0;
                }
                D_002372A4 = port;
                if (gFieldPad->pressed & 0x30000) {
                    MsgPlaySound(1);
                    SaveCardSwitchOut(oldPort);
                    SaveCardOpen(port);
                    gMenuCardStep = 1;
                    MenuDrawCardMessage(port);
                    SaveMessageDraw(0);
                }
            } else
                if ((gMenuPage != 0xE020) && (gMenuPage != 0xE021)) {
                if (gFieldPad->pressed & 0x40) {
                    MsgPlaySound(1);
                    sub = 0;
                } else
                    if (gFieldPad->pressed & 0x80) {
                    sub = 1;
                    MsgPlaySound(1);
                } else
                    if (gFieldPad->pressed & 4) {
                    MsgPlaySound(2);
                    if (sub == 0) {
                        if (SaveFileWriteStart(port, row) == 0) {
                            SaveMessageDraw(1);
                            gMenuCardGaugeState = 1;
                            D_00246808 = 2;
                            gMenuCardStep = 6;
                        } else {
                            SaveStatusDraw(1);
                            gMenuSaveList->result = 1;
                            gMenuCardStep = 5;
                        }
                    }
                    gMenuPage -= 0x10;
                } else
                    if (gFieldPad->pressed & 2) {
                    MsgPlaySound(3);
                    gMenuPage -= 0x10;
                }
            } else {
                if (gFieldPad->pressed & 0x40) {
                    sub = 0;
                    MsgPlaySound(1);
                } else
                    if (gFieldPad->pressed & 0x80) {
                    sub = 1;
                    MsgPlaySound(1);
                } else
                    if (gFieldPad->pressed & 4) {
                    MsgPlaySound(2);
                    if (sub == 0) {
                        if (SaveCardFormat(port) == 0) {
                            SaveMessageDraw(3);
                            gMenuCardGaugeState = 1;
                            D_00246808 = 7;
                            gMenuCardStep = 7;
                        } else {
                            SaveStatusDraw(1);
                            gMenuSaveList->result = 1;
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
                } else
                    if (gFieldPad->pressed & 2) {
                    do {
                        MsgPlaySound(2);
                        MenuCardBeepSet(0);
                        *(*((s32 **) 0x104010)) = 0;
                        MenuScreenFade(1);
                        gFieldMenuOpen = 3;
                        gFieldPad->pressed = 0;
                        gFieldPad->held = 0;
                    }
                    while (0);
                } else
                    if (gFieldPad->pressed & 0x10000) {
                    port++;
                } else
                    if (gFieldPad->pressed & 0x20000) {
                    port--;
                }
                if (port <= (-1)) {
                    port = 1;
                }
                if (port >= 2) {
                    port = 0;
                }
                D_002372A4 = port;
                if (gFieldPad->pressed & 0x30000) {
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
        gMenuState[0x31] = sub;
        gMenuState[0x30] = row;
        gMenuState[0x32] = port;
        McUpdate(port, row);
        if (McGetOperation() == 6) {
            D_0024680C = 0;
        } else {
            D_0024680C++;
        }
        if (gMenuCardStep != 0) {
            if ((*(*((u32 **) 0x104010))) == 0) {
                *(*((u32 **) 0x104010)) = 3;
            }
        } else
            if ((*(*((u32 **) 0x104010))) >= 3) {
            *(*((u32 **) 0x104010)) = 0;
        }
    }
}
