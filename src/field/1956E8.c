#include "common.h"
#include "field_msg.h"
#include "field_text.h"

extern s32 EvtScnrFlagGet(s32);
extern void TextClear(s32);

/* clears the text of box `which` (0xFF, or in the tutorial: all of it) */
void MsgTextClear(s32 which) {
    s32 box = which & 0xFF;

    if (box == 0xFF) {
        TextClear(0);
        return;
    }
    if (EvtScnrFlagGet(0x8DF) != 0) {
        TextClear(0);
        return;
    }
    TextClear(box);
}

extern u8 gMsgTextPage;
extern u8 gTextTexList[];
void MsgArrowShow(u16 kind, u16 where);


void TextBoxClear(TextRender *render);

/* clears the lines of an event box and shows its arrow */
void MsgEventBoxDraw(u16 left, u16 top, u16 right, u16 bottom) {
    TextRender render;
    s32 pixels;

    render.texture = gTextTexList;
    if (gMsgTextPage == 1) {
        render.page = 0;
    } else {
        render.page = 1;
    }
    pixels = (left - 2) * 16;
    render.x = pixels - pixels % 24 - 0xC;
    render.y = (top - 0x14) * 16;
    render.height = (bottom - top) * 16 - 0x18;
    render.stride = 0x200;
    render.width = 0x200 - render.x;
    TextBoxClear(&render);
    MsgArrowShow(0, 0);
}
