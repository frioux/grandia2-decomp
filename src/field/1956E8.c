#include "common.h"
#include "field_msg.h"

extern s32 EvtScnrFlagGet(s32);
extern void TextClear(s32);

void MsgTextClear(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 & 0xFF;
    if (temp_s0 == 0xFF) {
        TextClear(0);
        return;
    }
    if (EvtScnrFlagGet(0x8DF) != 0) {
        TextClear(0);
        return;
    }
    TextClear(temp_s0);
}

extern u8 gMsgTextPage;
extern u8 gTextTexList[];
void MsgArrowShow(u16 kind, u16 where);

typedef struct {
    u8 *font;
    s32 page;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 unk18;
    void *text;
} TextRender;

void TextBoxClear(TextRender *render);

void MsgEventBoxDraw(u16 left, u16 top, u16 right, u16 bottom) {
    TextRender render;
    s32 pixels;

    render.font = gTextTexList;
    if (gMsgTextPage == 1) {
        render.page = 0;
    } else {
        render.page = 1;
    }
    pixels = (left - 2) * 16;
    render.x = pixels - pixels % 24 - 0xC;
    render.y = (top - 0x14) * 16;
    render.height = (bottom - top) * 16 - 0x18;
    render.unk18 = 0x200;
    render.width = 0x200 - render.x;
    TextBoxClear(&render);
    MsgArrowShow(0, 0);
}
