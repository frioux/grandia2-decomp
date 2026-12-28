#include "common.h"
#include "field_msg.h"

extern s32 EvtScnrFlagGet(s32);
extern void func_0019EAD8(s32);

void func_001956E8(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 & 0xFF;
    if (temp_s0 == 0xFF) {
        func_0019EAD8(0);
        return;
    }
    if (EvtScnrFlagGet(0x8DF) != 0) {
        func_0019EAD8(0);
        return;
    }
    func_0019EAD8(temp_s0);
}

extern u8 D_00236E8C;
extern u8 D_002397C8[];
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

void func_0019ED68(TextRender *render);

void MsgEventBoxDraw(u16 left, u16 top, u16 right, u16 bottom) {
    TextRender render;
    s32 pixels;

    render.font = D_002397C8;
    if (D_00236E8C == 1) {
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
    func_0019ED68(&render);
    MsgArrowShow(0, 0);
}
