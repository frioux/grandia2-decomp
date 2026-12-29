#include "common.h"
#include "field_draw.h"
#include "field_msg.h"

typedef struct {
    u8 state;
    u8 unk1;
    u16 x;
    u16 y;
} Arrow;
extern Arrow D_00236DB0;
extern s32 D_00246A80;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXANIM D_002421B8;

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
    if (D_00236DB0.state == 0) {
        return;
    }
    sprite.tlist = &gMenuTexList;
    sprite.tanim = &D_002421B8;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    sprite.p.x = D_00236DB0.x;
    sprite.p.y = D_00236DB0.y;
    D_00246A80++;
    if (D_00246A80 >= 13) {
        D_00246A80 = 0;
    }
    DrawSprite2D(&sprite, D_00246A80 >> 2, -1.0f, 0x22);
}
