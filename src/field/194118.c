#include "common.h"
#include "field_msg.h"

void MsgHighlightClear(void) {
    if (gWin.state != WIN_CLOSED && (gWin.flags & WIN_HIGHLIGHT)) {
        gWin.flags &= ~WIN_HIGHLIGHT;
    }
}

extern u8 gMsgBoxKind; /* kind of the open box */
extern u8 gMsgForcedBox; /* box kind the request asked for */
extern s16 gMsgAutoCloseTimer;

/* Opens the text window over the given cells; 1 if it is already open. */
s32 MsgWindowOpen(u8 left, u8 top, u8 right, u8 bottom, u8 *text) {
    s32 result;

    gWin.timer = 0;
    result = 1;
    if (gWin.state == WIN_CLOSED) {
    gWin.state = 1;
    if (gMsgBoxKind == 1 || gMsgBoxKind == 2) {
        gWin.flags = WIN_LAYOUT;
    } else if (gMsgBoxKind == 0x80) {
        if (gMsgAutoCloseTimer != 0) {
            gWin.flags = 0x1001;
        } else {
            gWin.flags = 0x3001;
        }
    }
    gWin.rect[0] = left;
    gWin.rect[1] = top;
    gWin.rect[2] = right;
    gWin.rect[3] = bottom;
    gWin.x = 0;
    gWin.line = 0;
    gWin.timer = 0;
    gWin.choice = 0;
    if (gMsgForcedBox >= 5) {
        gWin.text = text + 2;
    } else {
        gWin.text = text;
    }
        result = 0;
    }
    return result;

}
