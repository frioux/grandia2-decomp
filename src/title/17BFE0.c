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
extern s32 func_00179B70(s32 sound);
extern void func_0017ADF0(s32 port, s32 file);
extern s32 func_0017AF78(s32 kind);
extern void func_0017B300(void);
extern void func_0017BD20(Record *record);
extern void func_0017BDA0(s32 port);
extern void func_0017C9F0(void);
extern void func_0017EB20(s32 text, void *window, s32 size, s32 width);

extern s32 gCardPortShown;
extern s32 gCardMessageRows;
extern s8 gTitleFading;
extern s32 gTitleResult;
extern Pad *titlePad;
extern s32 D_00187B60;
extern s32 D_00187B64;
extern s32 D_00187B6C;
extern s32 D_00187C28;
extern u8 D_00187C50[];
extern Cursor D_00187C70;
extern s32 D_00187CB8;
extern Record *D_0018BA80;
extern s32 D_0018BA84;
extern s32 D_0018C804;
extern s32 D_0018C808;
extern s32 D_0018C83C;
extern char D_0018CDE0[];
extern s32 D_0018EF94;
extern s32 D_0018EF98;
extern s32 D_0018EF9C;

void func_0017BFE0(void) {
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

    if (D_00187C28 != 0) {
        count = 23;
    }
    record = D_0018BA80;
    line = D_00187C70.line;
    no = D_00187C70.no;
    port = D_00187C70.port;
    mode = D_00187B64;
    gCardPortShown = port;
    card = CardGetPort(port);
    if ((*(s32 (**)(s32))mcStatSlot)(port) != 0) {
        CardUpdate(port, line);
        return;
    }
    state = D_00187CB8;
    if (state == 1) {
        D_00187B6C = 0;
        if (D_0018EF94 == 3 && card->unk4C != 1) {
            func_0017AF78(2);
            record->kind = 2;
            D_00187CB8 = 5;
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
                (*(void (**)(void *, s32, s32))memsetSlot)(D_0018BA80, 0, count * sizeof(Record));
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
                        func_0017ADF0(port, D_00187B6C - 1);
                        record++;
                    }
                    if (D_00187B6C < count) {
                        record->kind = CardLoadSlot(port, D_00187B6C);
                    }
                    D_00187B6C++;
                }
                if (record->kind == 0xFFFFFF01 || record->kind == 0xFFFFFF03) {
                    s32 kind = record->kind;

                    record = D_0018BA80;
                    D_00187CB8 = 3;
                    record->kind = kind;
                    *(*(u32 **)0x104010) = 0;
                }
            } else {
                D_00187CB8 = 3;
            }
        } else if (CardAnalyzeSaveSize() == 0) {
            if (D_00187B60 < 0) {
                func_0017EB20(D_0018C83C, D_00187C50, 4, 0x200);
                gCardMessageRows = 1;
                D_00187B60 = 60;
            } else if (D_00187B60 != 0) {
                D_00187B60--;
            } else {
                CardSetSaveData(D_0018BA84);
                D_00187CB8 = 1;
                gTitleFading = -1;
                gTitleResult = 0x10000;
                FadeBegin(1);
                func_0017B300();
            }
            return;
        } else {
            func_0017AF78(2);
            record = D_0018BA80;
            record->kind = 2;
            D_00187CB8 = 5;
            D_0018EF98 = 0;
            func_0017EB20(D_0018C804, D_00187C50, 10, 0x200);
        }
    } else if (state == 3) {
        D_0018EF94 = 6;
        D_00187CB8 = 4;
    } else if (state == 4) {
        if (record->kind == 0xFFFFFF01 || record->kind == 0xFFFFFF03) {
            func_0017ADF0(port, 0);
        } else {
            func_0017C9F0();
            func_0017BD20(&D_0018BA80[line]);
        }
        D_00187CB8++;
    } else if (state == 5) {
        D_00187CB8 = 0;
    } else if (state == 6) {
        CardShowMessage(2);
        if (CardLoadSlot(port, line) == 0) {
            D_0018EF98 = 1;
            D_0018EF94 = 3;
            D_00187CB8 = 1;
        } else {
            func_0017AF78(2);
            record->kind = 2;
            D_00187CB8 = 5;
            func_0017EB20(D_0018C804, D_00187C50, 10, 0x200);
        }
    } else if (state == 7) {
        D_00187CB8 = 1;
        CardShowMessage(0);
        func_0017BDA0(port);
        CardClosePort(port);
        CardStartMount(port);
    } else {
        D_0018EF94 = 6;
        if (D_00187C28 == 1 && (titlePad->held & 0x200)) {
            record = D_0018BA80;
            record += D_0018EF9C;
            for (i = D_0018EF9C; i < D_0018EF9C + rows; i++, record++) {
                s32 above = D_0018EF9C - 3;

                (*(void (**)(s32, char *, s32))njPrintSlot)((i - above) | 0x20000, D_0018CDE0, record->kind);
            }
            record = D_0018BA80;
        }
        if (record->kind == 1 || record->kind == 2) {
            if (titlePad->pressed & 2) {
                CardClosePort(port);
                CardStartMount(port);
                D_00187CB8 = 1;
                CardShowMessage(0);
            }
        } else if (record->kind != 0xFFFFFF01 && card->unk4C == 0) {
            mode = 0xE800;
            CardClosePort(port);
            CardStartMount(port);
            D_00187CB8 = 1;
            CardShowMessage(0);
            func_0017EB20(D_0018C804, D_00187C50, 10, 0x200);
            *(*(u32 **)0x104010) = 0;
        } else if (record->kind == 0xFFFFFF01 && card->unk4C == 1) {
            mode = 0xE800;
            CardClosePort(port);
            CardStartMount(port);
            D_00187CB8 = 1;
            CardShowMessage(0);
            func_0017EB20(D_0018C804, D_00187C50, 10, 0x200);
        } else if (mode == 0xE800) {
            if (record->kind != 0xFFFFFF01 && record->kind != 0xFFFFFF03) {
                if (titlePad->pressed & 4) {
                    if (D_0018BA80[line].kind == 0) {
                        func_0017EB20(D_0018C808, D_00187C50, 10, 0x200);
                        mode = 0xE810;
                        func_00179B70(2);
                        D_00187B60 = -1;
                    } else {
                        func_00179B70(4);
                    }
                } else {
                    if (titlePad->pressed & 0x20) {
                        line++;
                    } else if (titlePad->pressed & 0x10) {
                        line--;
                    }
                    if (line < 0) {
                        line = count - 1;
                        D_0018EF9C = count - rows;
                        func_0017C9F0();
                    }
                    if (line >= count) {
                        line = 0;
                        D_0018EF9C = 0;
                        func_0017C9F0();
                    }
                    if (line >= D_0018EF9C + rows) {
                        D_0018EF9C++;
                        func_0017C9F0();
                    }
                    if (line < D_0018EF9C) {
                        D_0018EF9C--;
                        func_0017C9F0();
                    }
                    if (titlePad->pressed & 0x30) {
                        func_00179B70(1);
                        func_0017BD20(&D_0018BA80[line]);
                    }
                }
            } else if (titlePad->pressed & 0x34) {
                func_00179B70(4);
            }
            if (!(titlePad->pressed & 0x34)) {
                if (titlePad->pressed & 2) {
                    func_00179B70(3);
                    *(*(u32 **)0x104010) = 0;
                    func_0017B300();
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
                        func_00179B70(1);
                        D_00187CB8 = 7;
                    }
                }
            }
        } else {
            if (titlePad->pressed & 0x40) {
                func_00179B70(1);
                no = 0;
            } else if (titlePad->pressed & 0x80) {
                no = 1;
                func_00179B70(1);
            } else if (titlePad->pressed & 4) {
                func_00179B70(2);
                if (no == 0) {
                    D_00187CB8 = 6;
                } else {
                    func_0017EB20(D_0018C804, D_00187C50, 10, 0x200);
                }
                mode = 0xE800;
            } else if (titlePad->pressed & 2) {
                func_0017EB20(D_0018C804, D_00187C50, 10, 0x200);
                mode = 0xE800;
                func_00179B70(3);
            }
        }
    }
    D_00187C70.line = line;
    D_00187B64 = mode;
    D_00187C70.no = no;
    D_00187C70.port = port;
    gCardPortShown = port;
    CardUpdate(port, line);
    if (D_00187CB8 != 0) {
        if (*(*(u32 **)0x104010) == 0) {
            *(*(u32 **)0x104010) = 3;
        }
    } else if (*(*(u32 **)0x104010) >= 3) {
        *(*(u32 **)0x104010) = 0;
    }
}
