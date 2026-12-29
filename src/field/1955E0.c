#include "common.h"
#include "field_msg.h"

extern u8 gMsgBoxKind; /* kind of the open box */
void MsgArrowShow(u16 kind, u16 where);

extern u16 gMsgArrowPendingShow; /* arrow to show when the timer ends */
extern u16 gMsgArrowPendingPlace;
void MsgCursorSet(u8 kind, u16 x, u16 y);

/* Code 0x17 inside a box: completes the page before the next speaker's. */
void MsgNextSpeaker(void) {
    gWin.x = 0;
    gWin.line = 0;
    gWin.flags |= WIN_WIDE_PAGE | WIN_PAGE_DONE | WIN_PAUSE;
    if (!(gWin.flags & WIN_AUTO)) {
        if (gMsgBoxKind == 2) {
            gWin.rect[1] = 0x13;
            MsgArrowShow(1, 0);
            NO_TAIL_CALL();
        } else {
            gWin.rect[1] = 1;
            MsgArrowShow(1, 1);
            NO_TAIL_CALL();
        }
    }
}
