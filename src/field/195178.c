#include "common.h"
#include "field_msg.h"

extern u8 gMsgFastForward;  /* fast-forwarding */
extern u16 gMsgLineDelay; /* frames per line */
extern u16 gTextFlags;
void MsgBoxTextClear(void);

extern u8 gMsgBoxKind; /* kind of the open box */
extern u8 gMsgFastForward; /* fast-forwarding */
void MsgArrowShow(u16 kind, u16 where);

/* Page code 0x1F. */
void MsgNewLine(void) {
    gWin.x = 0;
    gWin.line += 2;
    if (gTextFlags & 1) {
        MsgBoxTextClear();
    }
    if (gMsgFastForward == 0 && !(gWin.flags & (WIN_CHOICE | WIN_EVENT | 0x1000))) {
        gWin.flags |= WIN_TIMER | WIN_PAUSE;
        gWin.timer = gMsgLineDelay;
    }
}

/* Page code 0x1A: the page is complete. */
void MsgPageBreak(void) {
    gWin.x = 0;
    gWin.flags |= WIN_PAGE_DONE | WIN_PAUSE;
    gWin.line += 2;
    if (gTextFlags & 1) {
        MsgBoxTextClear();
    }
    gWin.line = 0;
    if (!(gWin.flags & 0x2000)) {
        if (gMsgBoxKind == 2) {
            MsgArrowShow(1, 0);
        } else {
            MsgArrowShow(1, 1);
        }
    }
    gMsgFastForward = 0;
}

extern u8 gMsgBoxSetupKind[];
extern u8 gMsgBoxKind; /* kind of the open box */
extern u8 *gMsgCursor; /* command or character being read */
void MsgBoxSetup(s32 type, u8 *left, u8 *top, u8 *right, u8 *bottom, u8 mode, u16 value, u8 *vars);
void MsgCursorSet(u8 kind, u16 x, u16 y);

void MsgChoiceBegin(void) {
    u8 rect[4];
    u8 low, high;

    if (gMsgBoxKind != 2) {
        if (gWin.hasHighlight == 0) {
            gWin.x = 0;
            gWin.choice = 0;
            gWin.line = 0;
            low = gMsgCursor[0];
            gMsgCursor++;
            high = gMsgCursor[0];
            gMsgCursor++;
            gWin.choiceCount = high >> 5;
            MsgBoxSetup(2, &rect[0], &rect[1], &rect[2], &rect[3], high >> 5, low | ((high & 0x1F) << 8), gMsgBoxSetupKind);
            gWin.rect[0] = rect[0];
            gWin.rect[1] = rect[1];
            gWin.flags |= WIN_CHOICE | WIN_LAYOUT;
            gWin.choiceText = gMsgCursor + 2;
        } else {
            gWin.flags |= WIN_PAUSE | WIN_LAYOUT;
            gMsgCursor--;
        }
        MsgCursorSet(0, 0, 0);
    }
}

extern u8 gMsgBoxSetupKind[];
extern u8 gMsgBoxKind; /* kind of the open box */
void MsgBoxSetup(s32 type, u8 *left, u8 *top, u8 *right, u8 *bottom, u8 mode, u16 value, u8 *vars);
void MsgEventBoxDraw(u8 left, u8 top, u8 right, u8 bottom);
void TextClear(s32 arg);
void MsgArrowShow(u16 kind, u16 where);

u8 *MsgEventBoxBegin(u8 *script) {
    u8 rect[4];
    u8 low, high;

    if (gMsgBoxKind != 2) {
        if (gWin.flags & WIN_EVENT_PAGE) {
            gWin.x = 0;
            gWin.line = 0;
            low = *script++;
            high = *script++;
            MsgBoxSetup(3, &rect[0], &rect[1], &rect[2], &rect[3], high >> 5, low | ((high & 0x1F) << 8), gMsgBoxSetupKind);
            MsgEventBoxDraw(rect[0], rect[1], rect[2], rect[3]);
            TextClear(2);
            gWin.rect[0] = rect[0];
            gWin.flags = (gWin.flags & ~WIN_EVENT_PAGE) | WIN_EVENT;
            gWin.rect[1] = rect[1];
            gWin.choiceText = script;
        } else {
            gWin.flags |= WIN_EVENT_PAGE | WIN_PAGE_DONE | WIN_PAUSE;
            script -= 2;
        }
        if (!(gWin.flags & WIN_AUTO)) {
            MsgArrowShow(1, 1);
        }
    }
    return script;
}
