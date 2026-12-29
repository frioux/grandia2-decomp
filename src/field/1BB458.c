#include "common.h"
#include "field_draw.h"
#include "field_msg.h"

typedef struct {
    u8 state;
    u8 unk1;
    u16 x;
    u16 y;
} Arrow;
extern Arrow gMsgArrow;
extern s32 gMsgPageCursorFrame;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXANIM gMsgUiPartsAnim;

/* the blinking arrow under a finished page of text */
void MsgDrawPageCursor(void) {
    NJS_SPRITE sprite;

    if (gMsg.id == MSG_NONE) {
        return;
    }
    if (gBoxes[0].kind == 0xFF && gBoxes[1].kind == gBoxes[0].kind) {
        return;
    }
    if (EvtScnrFlagGet(0x8F2) != 0) {
        return;
    }
    if (EvtScnrFlagGet(0x8D8) != 0) {
        return;
    }
    if (!(gWin.flags & WIN_PAGE_DONE)) {
        return;
    }
    if (gMsgArrow.state == 0) {
        return;
    }
    sprite.tlist = &gMenuTexList;
    sprite.tanim = &gMsgUiPartsAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    sprite.p.x = gMsgArrow.x;
    sprite.p.y = gMsgArrow.y;
    gMsgPageCursorFrame++;
    if (gMsgPageCursorFrame >= 13) {
        gMsgPageCursorFrame = 0;
    }
    DrawSprite2D(&sprite, gMsgPageCursorFrame >> 2, -1.0f, 0x22);
}
