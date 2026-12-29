#include "common.h"
#include "field_msg.h"

extern u8 gMsgBoxKind; /* kind of the open box */
extern u8 gMsgForcedBox; /* box kind the request asked for */
void MsgCursorSet(u8 kind, u16 x, u16 y);

/* Sets up box kind 0x80. */
void MsgCodeWinNotice(void) {
    if (gMsgBoxKind != 2) {
        gWin.flags |= 0x2000;
        if (gMsg.id == 0xEF00) {
            gMsgForcedBox = 6;
        } else {
            gMsgForcedBox = 5;
        }
        MsgCursorSet(0, 0, 0);
    }
}

typedef struct {
    u8 pad0[0x22];
    u8 shownFlags; /* every page end sets the low seven */
} SavedMsgState;

extern SavedMsgState *gSaveData;
extern u8 gMsgBoxKind; /* kind of the open box */
extern u8 gMsgFastForward; /* fast-forwarding */
void MsgTextClear(u8 arg);
void MsgArrowShow(u16 kind, u16 where);

/* finishes a page: waits for the player, with the arrow where the box wants it */
void MsgPageEnd(void) {
    gSaveData->shownFlags |= 0x7F;
    gWin.flags |= WIN_PAGE_DONE | WIN_CLOSING;
    if (gWin.flags & WIN_CHOICE) {
        MsgTextClear(0xFF);
        return;
    }
    if (!(*(u32 *)&gWin & 0x30000000)) { /* flags 0x1000 and 0x2000, read as a word */
        if (gMsgBoxKind == 2) {
            gWin.rect[1] = 0x13;
            MsgArrowShow(1, 0);
        } else {
            gWin.rect[1] = 1;
            MsgArrowShow(1, 1);
        }
    }
    if (EvtScnrFlagGet(0x8F2) != 0) {
        MsgTextClear(0xFF);
    }
    gMsgFastForward = 0;
}
