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
extern s32 D_00237298;
extern s32 D_002372A4;
extern s32 D_002372A8;
extern s32 D_002372AC;
extern s32 D_002372B0;
extern s32 D_002372B4;
extern s32 gMenuState[];
extern u8 D_002373E0;
extern s32 gMenuCardText[];
extern s32 D_0023875C;
extern u8 gMenuTextTexList[];
extern u16 gMenuPage;
extern s8 gDebugEnabled;
extern Slot *D_0023A390;
extern u8 gFieldMenuOpen;
extern Pad *gFieldPad;
extern s32 D_00246804;
extern s32 D_00246808;
extern s32 D_0024680C;
extern s32 D_0024683C;

void MsgPlaySound(s32 sound);
void TextDrawSjisProportional(s32 text, void *window, s32 line, s32 flags);
void func_001A3E50(s32 flag);
void MenuCardRowsDraw();
void MenuDrawCardMessage(s32 index);
void func_001B51A8(s32 lit);
CardInfo *McGetWork(s32 port);
void func_00204AE0(s32 port);
void func_00204B48(s32 port);
void McUpdate(s32 port, s32 row);
void SaveMessageDraw(s32 value);
void SaveSlotRead(s32 port, s32 row);
void func_00206148(s32 which);
s32 func_002061B8(s32 port);
s32 func_00206218(s32 port, s32 row);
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
    oldScroll = D_0024683C;
    count = 10;
    if (gDebugEnabled != 0) {
        count = 0x17;
    }
    oldPort = port;
    lines = (gMenuPage & 0xF) ? (2) : (6);
    slots = D_0023A390;
    sub = gMenuState[0x31];
    D_002372A4 = port;
    row = gMenuState[0x30];
    info = McGetWork(port);
    if (D_0024680C >= 0xA8C) {
        func_00206148(3);
        TextDrawSjisProportional(D_0023875C, gMenuTextTexList, 6, 0x200);
        slots->result = 3;
        D_00237298 = 5;
        D_0024680C = 0;
        func_00204B48(port);
        asm("");
    } else
        if (mcStat(port) != 0) {
        if (D_00237298 == 7) {
            D_00237298 = 1;
        }
        if (D_00237298 == 6) {
            D_00237298 = 1;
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
            func_00204B48(port);
            func_00204AE0(port);
            if ((info->unk4C != 1) || (info->unk4 != 0)) {
                slots->result = 4;
                func_00206148(4);
                slots = D_0023A390;
                D_00237298 = 5;
            } else {
                D_002372AC = 0x78;
                D_002372B0 = 6;
            }
            D_00246808 = 0;
        }
        if (D_00246808 == 2) {
            if ((info->unk4C != 1) || (info->unk4 != 0)) {
                slots->result = 1;
                func_00206148(1);
                slots = D_0023A390;
                D_00237298 = 5;
            } else {
                if (D_002372A8 != 0) {
                    D_002372B0 = 5;
                } else {
                    D_002372B0 = 4;
                }
                D_002372AC = 0x78;
            }
            D_00246808 = 0;
        }
        if (D_00237298 == 1) {
            D_00246804 = 0;
            if ((D_00246808 == 2) && (info->unk4C != 1)) {
                slots->result = 1;
                func_00206148(1);
                D_00237298 = 5;
            } else
                if ((D_00246808 == 7) && (info->unk4C != 1)) {
                slots->result = 1;
                func_00206148(1);
                D_00237298 = 5;
            } else {
                s32 r = McGetOperation();
                if (r != 6) {
                    D_00246808 = r;
                }
            }
        } else
            if (D_00237298 == 2) {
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
                        slots = D_0023A390;
                        D_00237298 = 3;
                        slots->result = r;
                    }
                } else {
                    D_00237298 = 3;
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
                    (*((void (**)(void *, s32, s32)) memsetSlot))(D_0023A390, 0, count * 0x3C);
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
                        slots = D_0023A390;
                        D_00237298 = 3;
                        slots->result = r;
                    }
                } else {
                    D_00237298 = 3;
                }
            }
        } else
            if (D_00237298 == 3) {
            D_00246808 = 6;
            D_00237298 = 4;
        } else
            if (D_00237298 == 4) {
            if ((slots->result == 0xFFFFFF01) || (slots->result == 0xFFFFFF03)) {
                SaveSlotRead(port, 0);
            } else {
                MenuCardRowsDraw();
            }
            D_00237298++;
        } else
            if (D_00237298 == 5) {
            D_00237298 = 0;
        } else
            if (D_00237298 == 6) {
            D_00237298 = 1;
        } else
            if (D_00237298 == 7) {
            D_00237298 = 1;
        } else {
            D_00246808 = 6;
            D_002373E0 = 0;
            info = McGetWork(port);
            data = (CardData *) (((u8 *) info) + 0x14);
            if (((((u32) (slots->result - 1)) < 2) || (slots->result == 4)) || (slots->result == 3)) {
                if (gFieldPad->pressed & 2) {
                    func_00204B48(port);
                    do {
                    }
                    while (0);
                    func_00204AE0(port);
                    do {
                    }
                    while (0);
                    D_00237298 = 1;
                    SaveMessageDraw(0);
                    TextDrawSjisProportional(gMenuCardText[4], gMenuTextTexList, 6, 0x200);
                    TextDrawSjisProportional((gMenuPage != 0xE000) ? (gMenuCardText[13]) : (gMenuCardText[12]), gMenuTextTexList, 0xB, 0x80);
                }
            } else
                if ((slots->result != 0xFFFFFF01) && (info->unk4C != 1)) {
                func_00204B48(port);
                func_00204AE0(port);
                D_00237298 = 1;
                gMenuPage &= 0xFFCD;
                SaveMessageDraw(0);
                TextDrawSjisProportional(gMenuCardText[4], gMenuTextTexList, 6, 0x200);
            } else
                if ((slots->result == 0xFFFFFF01) && (info->unk4C == 1)) {
                func_00204B48(port);
                func_00204AE0(port);
                D_00237298 = 1;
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
                        D_0024683C = row;
                        gMenuPage ^= 1;
                        lines = (gMenuPage & 0xF) ? (2) : (6);
                        if ((row + lines) >= count) {
                            D_0024683C = row - lines;
                            if ((row - lines) < 0) {
                                D_0024683C = 0;
                            }
                        }
                    }
                    if (row < 0) {
                        row = count - 1;
                        D_0024683C = count - lines;
                    }
                    if (row >= count) {
                        row = 0;
                        D_0024683C = 0;
                    }
                    if (row >= (D_0024683C + lines)) {
                        D_0024683C++;
                    }
                    if (row < D_0024683C) {
                        D_0024683C--;
                    }
                    do {
                    }
                    while (0);
                    if (oldScroll != D_0024683C) {
                        MenuCardRowsDraw();
                    }
                    if (gFieldPad->pressed & 0x30) {
                        MsgPlaySound(1);
                    } else
                        if ((!(gFieldPad->pressed & 0x400)) && (gFieldPad->pressed & 4)) {
                        if ((D_0023A390[row].result != 0) && (data->unk26 < 0x82)) {
                            func_00206148(5);
                            do {
                            }
                            while (0);
                            D_00237298 = 5;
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
                            func_001B51A8(0);
                            *(*((s32 **) 0x104010)) = 0;
                            func_001A3E50(1);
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
                    func_00204B48(oldPort);
                    func_00204AE0(port);
                    D_00237298 = 1;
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
                        if (func_00206218(port, row) == 0) {
                            SaveMessageDraw(1);
                            D_002373E0 = 1;
                            D_00246808 = 2;
                            D_00237298 = 6;
                        } else {
                            func_00206148(1);
                            D_0023A390->result = 1;
                            D_00237298 = 5;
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
                        if (func_002061B8(port) == 0) {
                            SaveMessageDraw(3);
                            D_002373E0 = 1;
                            D_00246808 = 7;
                            D_00237298 = 7;
                        } else {
                            func_00206148(1);
                            D_0023A390->result = 1;
                            D_00237298 = 5;
                        }
                    } else {
                        func_00204B48(port);
                        func_00204AE0(port);
                        D_00237298 = 1;
                        MenuDrawCardMessage(port);
                        SaveMessageDraw(0);
                    }
                    gMenuPage -= 0x20;
                } else
                    if (gFieldPad->pressed & 2) {
                    do {
                        MsgPlaySound(2);
                        func_001B51A8(0);
                        *(*((s32 **) 0x104010)) = 0;
                        func_001A3E50(1);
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
                    func_00204B48(oldPort);
                    func_00204AE0(port);
                    D_00237298 = 1;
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
        if (D_00237298 != 0) {
            if ((*(*((u32 **) 0x104010))) == 0) {
                *(*((u32 **) 0x104010)) = 3;
            }
        } else
            if ((*(*((u32 **) 0x104010))) >= 3) {
            *(*((u32 **) 0x104010)) = 0;
        }
    }
}
