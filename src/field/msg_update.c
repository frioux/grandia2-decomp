/*
 * The update of an open message box.
 */
#include "common.h"
#include "field_msg.h"

extern u8 *gMsgCursor; /* command or character being read */
extern u8 gMsgBoxSetupKind[];
extern u8 gMsgBoxKind;  /* kind of the open box */
extern u8 gMsgFastForward;  /* fast-forwarding */
extern u8 gMsgSoundWait;  /* waiting for a sound to load */
extern u8 gMsgAutoAdvanceState;  /* state of the advance-by-itself count */
extern u16 gMsgAutoAdvanceTimer; /* frames before a full page advances by itself */
extern s16 gMsgAutoCloseTimer; /* frames before the message closes itself */

void MsgLayout(void);
void MsgClose(void);
void MsgPlaySound(s32 sound);
void MsgChoiceRedraw(void);
void MsgBoxClose(u8 kind);
void MsgArrowShow(s32 show, s32 which);
void ScriptVarWrite(s32 size, s32 var, s32 value);
void MsgTextClear(s32 arg);
void MsgBoxSetup(u8 kind, u8 *left, u8 *top, u8 *right, u8 *bottom, s32 a, s32 b, u8 *c);
s32 EvtMsgTileRectClear(u8 left, u8 top, u8 right, u8 bottom);

/* The window's frame: fast-forward, the text timer, choices and page waits. */
void MsgUpdate(void) {
    u8 rect[4];

    if (gWin.state == WIN_CLOSED) {
        return;
    }
    if (gMsgAutoAdvanceState != 2 && !gMsgFastForward && !gMsgSoundWait && !(gWin.flags & WIN_EVENT_PAGE)
        && !EvtScnrFlagGet(0x8F2) && !EvtScnrFlagGet(0x8F5) && !(gWin.flags & WIN_PAGE_DONE)
        && !(gWin.flags & WIN_CHOICE) && !(gWin.flags & WIN_EVENT) && (gFieldPad->pressed & PAD_B)) {
        gFieldPad->pressed &= 0xFFFFFFFD;
        gWin.flags = (gWin.flags | WIN_TIMER) & ~WIN_LAYOUT;
        gWin.timer = 2.0f;
        gMsgFastForward |= 1;
        return;
    }
    if (gMsgAutoAdvanceState == 1 && (gWin.flags & WIN_PAGE_DONE)) {
        if (gMsgAutoAdvanceTimer != 0) {
            gWin.flags = (gWin.flags & ~WIN_PAGE_DONE) | WIN_TIMER;
            gMsgAutoAdvanceState = 2;
            gWin.timer = gMsgAutoAdvanceTimer + 1;
        } else {
            gMsgAutoAdvanceState = 0;
            if (gMsgBoxKind == 2) {
                MsgArrowShow(1, 0);
            } else {
                MsgArrowShow(1, 1);
            }
        }
    }
    if (gWin.flags & WIN_TIMER) {
        if (EvtScnrFlagGet(0x8CA)) {
            if (gWin.timer > 0.0) {
                gWin.timer -= 1.2;
            } else {
                gWin.timer = 0;
            }
        } else if (gWin.timer != 0) {
            gWin.timer -= 1.0;
        }
        if (gMsgAutoAdvanceState == 1 && gMsgAutoAdvanceTimer != 0) {
            gMsgAutoAdvanceTimer--;
        }
        if (gWin.timer == 0) {
            gWin.flags = (gWin.flags & ~WIN_TIMER) | WIN_LAYOUT;
            if (gMsgAutoAdvanceState == 2) {
                gWin.flags |= WIN_PAGE_DONE;
                gMsgAutoAdvanceState = 0;
                if (gMsgBoxKind == 2) {
                    MsgArrowShow(1, 0);
                } else {
                    MsgArrowShow(1, 1);
                }
            }
        }
    }
    if (gWin.flags & WIN_LAYOUT) {
        gWin.flags &= ~WIN_LAYOUT;
        gMsgCursor = gWin.text;
        MsgLayout();
        gWin.text = gMsgCursor;
    }
    if (gWin.flags & WIN_CHOICE) {
        if (gWin.flags & WIN_PAGE_DONE) {
            if ((gFieldPad->pressed & PAD_UP) && gWin.choice != 0) {
                MsgPlaySound(1);
                gWin.choice--;
                MsgTextClear(2);
                MsgChoiceRedraw();
            }
            if ((gFieldPad->pressed & PAD_DOWN) && gWin.choice < gWin.choiceCount - 1) {
                MsgPlaySound(1);
                gWin.choice++;
                MsgTextClear(2);
                MsgChoiceRedraw();
            }
            if (gFieldPad->pressed & PAD_A) {
                ScriptVarWrite(2, 0x120, gWin.choice + 1);
                if (gWin.flags & WIN_CLOSING) {
                    gWin.flags = 0;
                    EvtMsgTileRectClear(gBoxes[1].left, gBoxes[1].top, gBoxes[1].right, gBoxes[1].bottom);
                    gWin.state = WIN_CLOSED;
                } else {
                    gWin.flags = (gWin.flags & ~(WIN_CHOICE | WIN_PAGE_DONE)) | WIN_LAYOUT;
                    gWin.rect[0] = 1;
                    gWin.rect[1] = 0x13;
                    gWin.x = 0;
                    gWin.line = 0;
                    gWin.choiceCount = 0;
                }
                MsgBoxClose(1);
                MsgTextClear(2);
                gMsgFastForward = 0;
            }
        }
    } else if (gWin.flags & WIN_EVENT) {
        if (!(gWin.flags & WIN_TIMER)) {
            if (gWin.flags & WIN_PAGE_DONE) {
                if ((gWin.flags & (WIN_NO_ARROW | WIN_AUTO)) || (gFieldPad->pressed & (PAD_A | PAD_B))) {
                    if (gWin.flags & WIN_CLOSING) {
                        /* the loop emits nothing but keeps the address of
                           gWin.state apart, as the disc has it */
                        do {
                            gWin.flags = 0;
                        } while (0);
                        gWin.state = WIN_CLOSED;
                        MsgTextClear(0xFF);
                    } else {
                        gWin.flags = (gWin.flags & ~(WIN_AUTO | WIN_EVENT | WIN_PAGE_DONE)) | WIN_LAYOUT;
                        MsgTextClear(0xFF);
                        MsgBoxClose(0);
                        MsgBoxClose(1);
                        if (gWin.flags & WIN_WIDE_PAGE) {
                            gWin.flags &= ~WIN_WIDE_PAGE;
                        }
                        MsgBoxSetup(gMsgBoxKind - 1, &rect[0], &rect[1], &rect[2], &rect[3], 3, 0, gMsgBoxSetupKind);
                        gWin.rect[0] = rect[0];
                        gWin.rect[1] = rect[1];
                        gWin.x = 0;
                        gWin.line = 0;
                    }
                    gMsgFastForward = 0;
                }
            } else {
                gWin.flags |= WIN_LAYOUT;
            }
        }
    } else if (gMsgAutoCloseTimer != 0) {
        if (--gMsgAutoCloseTimer == 0) {
            MsgClose();
        }
    } else if (gWin.flags & WIN_PAGE_DONE) {
        if ((gWin.flags & (WIN_NO_ARROW | WIN_AUTO)) || EvtScnrFlagGet(0x8F2)
            || (gFieldPad->pressed & (PAD_A | PAD_B))) {
            if (!(gWin.flags & (WIN_NO_ARROW | WIN_AUTO))) {
                EvtScnrFlagGet(0x8F2);
            }
            if (gWin.flags & WIN_CLOSING) {
                gWin.state = WIN_CLOSED;
                gWin.flags = 0;
                if (gMsgBoxKind == 1) {
                    MsgTextClear(0);
                } else {
                    MsgTextClear(2);
                }
                gMsgBoxKind = 0xFF;
            } else {
                if (gWin.flags & WIN_WIDE_PAGE) {
                    gWin.flags &= ~WIN_WIDE_PAGE;
                    MsgBoxClose(gMsgBoxKind);
                    MsgBoxSetup(gMsgBoxKind - 1, &rect[0], &rect[1], &rect[2], &rect[3], 3, 0, gMsgBoxSetupKind);
                }
                gWin.flags = (gWin.flags & ~(WIN_AUTO | WIN_PAGE_DONE)) | WIN_LAYOUT;
                if (!(gWin.flags & WIN_EVENT_PAGE) && !(gWin.flags & 0x8000)) {
                    if (gMsgBoxKind == 1) {
                        MsgTextClear(0);
                    } else {
                        MsgTextClear(2);
                    }
                }
                gMsgFastForward = 0;
                gWin.flags &= ~0x8000;
            }
        }
    }
}
