/* PARKED: about 44%, same size. Register allocation in the loop and order of the stores into the render request; the two extra call arguments are probably not real. */
#include "common.h"
#include "field_msg.h"

extern u8 D_00236E8C;
extern u16 D_00237292;
extern u8 D_002397C8[];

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

void func_0019F2A8(TextRender *render, u8 kind, u32 i);

/* Draws a blank over the open box's text page. */
void MsgBoxTextClear(void) {
    TextRender render;
    u16 blank = 0x20;
    u32 i;

    D_00237292 |= 0x8000;
    for (i = 0; i < 2; i++) {
        if (gBoxes[1 - i].kind != 0xFF) {
            render.font = D_002397C8;
            render.page = (gBoxes[1 - i].kind == 0 ? 0 : 2) + D_00236E8C;
            render.height = 0x80;
            render.x = 0x1E8;
            render.y = 0x68;
            render.unk18 = 0x200;
            render.text = &blank;
            render.width = 0x200;
            func_0019F2A8(&render, gBoxes[1 - i].kind, i);
            break;
        }
    }
    D_00237292 &= 0x7FFF;
}
