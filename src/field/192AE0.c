#include "common.h"
#include "field_msg.h"

void MsgBoxesInit(void) {
    s32 i;
    u8 kind = 0xFF;

    for (i = 1; i >= 0; i--) {
        gBoxes[i].kind = kind;
    }
}

extern u8 gMsgBoxKind; /* kind of the open box */
extern u8 gMsgFastForward; /* fast-forwarding */
void MsgPortraitsInit(void);
void MsgWinTilesUpdate(void);

void MsgWinUpdate(void) {
    s32 unused[2];
    s32 i;

    if (EvtScnrFlagGet(0x8D8) != 0) {
        if (gWin.flags & WIN_PAGE_DONE) {
            if (gWin.flags & WIN_CLOSING) {
                gWin.flags = 0;
                gWin.state = WIN_CLOSED;
                gMsgBoxKind = 0xFF;
                MsgPortraitsInit();
            } else {
                if (gWin.flags & WIN_WIDE_PAGE) {
                    gWin.flags &= ~WIN_WIDE_PAGE;
                }
                gMsgFastForward = 0;
                gWin.flags = (gWin.flags | WIN_LAYOUT) & 0x77F7;
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            unused[i] = 0;
            if (gBoxes[i].kind != 0xFF) {
                if (gBoxes[i].flags & BOX_OPENING) {
                    gBoxes[i].flags = (gBoxes[i].flags & 0xFE) | 0x84;
                }
                if (gBoxes[i].flags & BOX_CLOSING) {
                    gBoxes[i].flags = (gBoxes[i].flags & 0xFD) | 0x80;
                }
            }
        }
        MsgWinTilesUpdate();
    }
}

void EvtMsgTileFramePlain(u8 left, u8 top, u8 right, u8 bottom);
void EvtMsgTileRectClear(u8 left, u8 top, u8 right, u8 bottom);
void EvtMsgTileFrame(u8 left, u8 top, u8 right, u8 bottom);

/* Removes the boxes marked for it, then creates the new ones. */
void MsgWinTilesUpdate(void) {
    s32 i;
    u8 left, top, right, bottom, kind;

    for (i = 0; i < 2; i++) {
        if (gBoxes[i].kind != 0xFF && (gBoxes[i].flags & BOX_NEW) && (gBoxes[i].flags & BOX_REMOVE)) {
            gBoxes[i].kind = 0xFF;
            gBoxes[i].flags = 0;
            EvtMsgTileRectClear(gBoxes[i].left, gBoxes[i].top, gBoxes[i].right, gBoxes[i].bottom);
        }
    }
    for (i = 0; i < 2; i++) {
        if (gBoxes[i].kind != 0xFF && (gBoxes[i].flags & BOX_NEW) && !(gBoxes[i].flags & BOX_REMOVE)) {
            gBoxes[i].flags &= ~BOX_NEW;
            left = gBoxes[i].left;
            top = gBoxes[i].top;
            right = gBoxes[i].right;
            bottom = gBoxes[i].bottom;
            kind = gBoxes[i].kind;
            if (kind == 3) {
                EvtMsgTileFramePlain(left, top, right, bottom);
            } else {
                EvtMsgTileFrame(left, top, right, bottom);
            }
        }
    }
}
