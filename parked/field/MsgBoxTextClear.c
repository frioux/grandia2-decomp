/* PARKED at score 297 of 204 bytes: register allocation in the loop. */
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

void func_0019F2A8(TextRender *render);

/* Draws a blank over the open box's text page. */
void MsgBoxTextClear(void) {
    TextRender render;
    u16 blank = 0x20;
    u32 i;

    D_00237292 |= 0x8000;
    for (i = 0; i < 2; i++) {
        if (gBoxes[1 - i].kind != 0xFF) {
            do {
            } while (0); /* the empty loops emit nothing; they move registers */
            render.page = (gBoxes[1 - i].kind == 0 ? 0 : 2) + D_00236E8C;
            do {
            } while (0);
            render.font = D_002397C8;
            render.y = 0x68;
            render.height = 0x80;
            render.x = 0x1E8;
            render.width = 0x200;
            render.unk18 = 0x200;
            render.text = &blank;
            func_0019F2A8(&render);
            break;
        }
    }
    D_00237292 &= 0x7FFF;
}
