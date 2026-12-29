/*
 * Skipping the rest of a message page.
 */
#include "common.h"
#include "field_msg.h"

extern u8 gMsgScriptWaitState;  /* window state the script waits on */
extern u8 gMsgBoxKind;  /* kind of the open box */
extern u8 gMsgForcedBox;  /* forced box */
extern u8 *gMsgCursor; /* command or character being read */
extern u8 gMsgFastForward;  /* fast-forwarding */
extern u16 gMsgCharDelay; /* frames per character */
extern u8 gMsgAutoAdvanceState;

/* Declared as returning values here: the calls were compiled that way. */
s32 MsgBoxSetup(u8 kind, u8 *left, u8 *top, u8 *right, u8 *bottom, u8 face,
                   u16 name, u8 *out);
s32 MsgWindowOpen(u8 left, u8 top, u8 right, u8 bottom, u8 *text);

/* Skips to the zero-terminated end of the page's 0x17 sequence. */
s32 MsgSkipPage(void) {
    u8 rect[5];
    u8 *p;
    u8 c;

    gMsgFastForward = 0;
    gMsgCharDelay = 1;
    gMsgAutoAdvanceState = 0;
    gWin.flags &= 0xF3FF;
    if (gWin.flags & WIN_CHOICE) {
        gWin.choiceText = gMsgCursor;
        gMsgCursor--;
        c = *gMsgCursor++;
        gMsgScriptWaitState = 0;
        gWin.choiceCount = c >> 5;
        gWin.rect[0] = rect[0];
        gWin.rect[1] = rect[1];
        MsgWindowOpen(rect[0], rect[1], rect[2], rect[3], gMsgCursor);
        p = gMsgCursor;
        while (*p++ != 0x17 || *p++ != 0) {
        }
        gMsgCursor = p;
    } else {
        if (gMsgForcedBox == 0) {
            MsgBoxSetup(gMsgBoxKind - 1, &rect[0], &rect[1], &rect[2], &rect[3], 0, 0, &rect[4]);
        } else {
            p = gMsgCursor;
            MsgBoxSetup(gMsgForcedBox, &rect[0], &rect[1], &rect[2], &rect[3],
                          p[1] >> 5, p[0] | ((p[1] & 0x1F) << 8), &rect[4]);
        }
        MsgWindowOpen(rect[0], rect[1], rect[2], rect[3], gMsgCursor);
        p = gMsgCursor;
        gMsgScriptWaitState = 0;
        while (*p++ != 0x17 || *p != 0) {
        }
        p++;
        gMsgCursor = p;
        do { /* matching quirk */
            gWin.flags &= 0xF4DF;
        } while (0);
    }
    return 1;
}
