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
    u8 unk22;
} Unk23A358;

extern Unk23A358 *gSaveData;
extern u8 gMsgBoxKind; /* kind of the open box */
extern u8 gMsgFastForward; /* fast-forwarding */
void MsgTextClear(u8 arg);
void MsgArrowShow(u16 kind, u16 where);

void MsgPageEnd(void) {
    gSaveData->unk22 |= 0x7F;
    gWin.flags |= WIN_PAGE_DONE | WIN_CLOSING;
    if (gWin.flags & WIN_CHOICE) {
        MsgTextClear(0xFF);
        return;
    }
    if (!(*(u32 *)&gWin & 0x30000000)) {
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
