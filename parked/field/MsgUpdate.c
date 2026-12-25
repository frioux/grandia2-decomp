/*
 * Not yet matching; not built. Check with
 *   tools/decomp.py diff field parked/field/MsgUpdate.c
 * State: one instruction differs (the event path stores the window state
 * through another copy of the address high half). Needs compile.py, which
 * keeps the delay slot after its 1.2 literal empty.
 */
#include "common.h"
#include "field_msg.h"

extern u8 *D_00236E24; /* command or character being read */
extern u8 D_00236E08[];
extern u8 D_00236E09;  /* kind of the open box */
extern u8 D_00236E8E;  /* fast-forwarding */
extern u8 D_00236E8F;  /* waiting for a sound to load */
extern u8 D_00236E9A;  /* state of the advance-by-itself count */
extern u16 D_00236E9C; /* frames before a full page advances by itself */
extern s16 D_00236EA4; /* frames before the message closes itself */
extern FieldPad *D_00239834;

void MsgLayout(void);
void MsgClose(void);
void MsgPlaySound(s32 sound);
void MsgChoiceRedraw(void);
void MsgBoxClose(u8 kind);
void MsgArrowShow(s32 show, s32 which);
void ScriptVarWrite(s32 size, s32 var, s32 value);
void func_001956E8(s32 arg);
void func_00192D30(u8 kind, u8 *left, u8 *top, u8 *right, u8 *bottom, s32 a, s32 b, u8 *c);
s32 func_001B8098(u8 left, u8 top, u8 right, u8 bottom);

/* The window's frame: fast-forward, the text timer, choices and page waits. */
void MsgUpdate(void) {
    u8 rect[4];

    if (gWin.state == WIN_CLOSED) {
        return;
    }
    if (D_00236E9A != 2 && !D_00236E8E && !D_00236E8F && !(gWin.flags & WIN_EVENT_PAGE)
        && !func_00192360(0x8F2) && !func_00192360(0x8F5) && !(gWin.flags & WIN_PAGE_DONE)
        && !(gWin.flags & WIN_CHOICE) && !(gWin.flags & WIN_EVENT) && (D_00239834->pressed & PAD_B)) {
        D_00239834->pressed &= 0xFFFFFFFD;
        gWin.flags = (gWin.flags | WIN_TIMER) & ~WIN_LAYOUT;
        gWin.timer = 2.0f;
        D_00236E8E |= 1;
        return;
    }
    if (D_00236E9A == 1 && (gWin.flags & WIN_PAGE_DONE)) {
        if (D_00236E9C != 0) {
            gWin.flags = (gWin.flags & ~WIN_PAGE_DONE) | WIN_TIMER;
            D_00236E9A = 2;
            gWin.timer = D_00236E9C + 1;
        } else {
            D_00236E9A = 0;
            if (D_00236E09 == 2) {
                MsgArrowShow(1, 0);
            } else {
                MsgArrowShow(1, 1);
            }
        }
    }
    if (gWin.flags & WIN_TIMER) {
        if (func_00192360(0x8CA)) {
            if (gWin.timer > 0.0) {
                gWin.timer -= 1.2;
            } else {
                gWin.timer = 0;
            }
        } else if (gWin.timer != 0) {
            gWin.timer -= 1.0;
        }
        if (D_00236E9A == 1 && D_00236E9C != 0) {
            D_00236E9C--;
        }
        if (gWin.timer == 0) {
            gWin.flags = (gWin.flags & ~WIN_TIMER) | WIN_LAYOUT;
            if (D_00236E9A == 2) {
                gWin.flags |= WIN_PAGE_DONE;
                D_00236E9A = 0;
                if (D_00236E09 == 2) {
                    MsgArrowShow(1, 0);
                } else {
                    MsgArrowShow(1, 1);
                }
            }
        }
    }
    if (gWin.flags & WIN_LAYOUT) {
        gWin.flags &= ~WIN_LAYOUT;
        D_00236E24 = gWin.text;
        MsgLayout();
        gWin.text = D_00236E24;
    }
    if (gWin.flags & WIN_CHOICE) {
        if (gWin.flags & WIN_PAGE_DONE) {
            if ((D_00239834->pressed & PAD_UP) && gWin.choice != 0) {
                MsgPlaySound(1);
                gWin.choice--;
                func_001956E8(2);
                MsgChoiceRedraw();
            }
            if ((D_00239834->pressed & PAD_DOWN) && gWin.choice < gWin.choiceCount - 1) {
                MsgPlaySound(1);
                gWin.choice++;
                func_001956E8(2);
                MsgChoiceRedraw();
            }
            if (D_00239834->pressed & PAD_A) {
                ScriptVarWrite(2, 0x120, gWin.choice + 1);
                if (gWin.flags & WIN_CLOSING) {
                    gWin.flags = 0;
                    func_001B8098(gBoxes[1].left, gBoxes[1].top, gBoxes[1].right, gBoxes[1].bottom);
                    gWin.state = WIN_CLOSED;
                } else {
                    gWin.flags = (gWin.flags & ~(WIN_CHOICE | WIN_PAGE_DONE)) | WIN_LAYOUT;
                    gWin.rect[0] = 1;
                    gWin.rect[1] = 0x13;
                    gWin.line = 0;
                    gWin.x = 0;
                    gWin.choiceCount = 0;
                }
                MsgBoxClose(1);
                func_001956E8(2);
                D_00236E8E = 0;
            }
        }
    } else if (gWin.flags & WIN_EVENT) {
        if (!(gWin.flags & WIN_TIMER)) {
            if (gWin.flags & WIN_PAGE_DONE) {
                if ((gWin.flags & (WIN_NO_ARROW | WIN_AUTO)) || (D_00239834->pressed & (PAD_A | PAD_B))) {
                    if (gWin.flags & WIN_CLOSING) {
                        gWin.flags = 0;
                        gWin.state = WIN_CLOSED;
                        func_001956E8(0xFF);
                    } else {
                        gWin.flags = (gWin.flags & ~(WIN_AUTO | WIN_EVENT | WIN_PAGE_DONE)) | WIN_LAYOUT;
                        func_001956E8(0xFF);
                        MsgBoxClose(0);
                        MsgBoxClose(1);
                        if (gWin.flags & WIN_WIDE_PAGE) {
                            gWin.flags &= ~WIN_WIDE_PAGE;
                        }
                        func_00192D30(D_00236E09 - 1, &rect[0], &rect[1], &rect[2], &rect[3], 3, 0, D_00236E08);
                        gWin.rect[0] = rect[0];
                        gWin.rect[1] = rect[1];
                        gWin.x = 0;
                        gWin.line = 0;
                    }
                    D_00236E8E = 0;
                }
            } else {
                gWin.flags |= WIN_LAYOUT;
            }
        }
    } else if (D_00236EA4 != 0) {
        if (--D_00236EA4 == 0) {
            MsgClose();
        }
    } else if (gWin.flags & WIN_PAGE_DONE) {
        if ((gWin.flags & (WIN_NO_ARROW | WIN_AUTO)) || func_00192360(0x8F2)
            || (D_00239834->pressed & (PAD_A | PAD_B))) {
            if (!(gWin.flags & (WIN_NO_ARROW | WIN_AUTO))) {
                func_00192360(0x8F2);
            }
            if (gWin.flags & WIN_CLOSING) {
                gWin.state = WIN_CLOSED;
                gWin.flags = 0;
                if (D_00236E09 == 1) {
                    func_001956E8(0);
                } else {
                    func_001956E8(2);
                }
                D_00236E09 = 0xFF;
            } else {
                if (gWin.flags & WIN_WIDE_PAGE) {
                    gWin.flags &= ~WIN_WIDE_PAGE;
                    MsgBoxClose(D_00236E09);
                    func_00192D30(D_00236E09 - 1, &rect[0], &rect[1], &rect[2], &rect[3], 3, 0, D_00236E08);
                }
                gWin.flags = (gWin.flags & ~(WIN_AUTO | WIN_PAGE_DONE)) | WIN_LAYOUT;
                if (!(gWin.flags & WIN_EVENT_PAGE) && !(gWin.flags & 0x8000)) {
                    if (D_00236E09 == 1) {
                        func_001956E8(0);
                    } else {
                        func_001956E8(2);
                    }
                }
                D_00236E8E = 0;
                gWin.flags &= ~0x8000;
            }
        }
    }
}
