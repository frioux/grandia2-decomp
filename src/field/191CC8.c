#include "common.h"
#include "field_msg.h"

extern u8 gMsgTextPage;
extern u8 gMsgTextPageShown;
s32 EvtScnrFlagGet(s32 flag);
void MsgBoxDrawPrompts(void);
void MsgTileGridDraw(void);
void MsgDrawPortraits(void);
void MsgDrawPageCursor(void);

/* Once a box has closed, gives the field its controls back. */
void MsgFrameEnd(void) {
    gMsgTextPageShown = gMsgTextPage;
    if ((gBoxes[0].flags & 4) || (gBoxes[1].flags & 4)) {
        MsgBoxDrawPrompts();
        MsgTileGridDraw();
        if (!EvtScnrFlagGet(0x8D8)) {
            MsgDrawPortraits();
            MsgDrawPageCursor();
        }
    }
}
