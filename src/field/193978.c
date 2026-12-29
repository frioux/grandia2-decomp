#include "common.h"
#include "field_msg.h"
#include "field_text.h"

extern u8 gMsgTextPage;
extern u16 gTextFlags;
extern u8 gTextTexList[];


void TextDrawChar(TextRender *render);

/* Draws a blank over the open box's text page. */
void MsgBoxTextClear(void) {
    TextRender render;
    u16 blank = 0x20;
    u32 i;

    gTextFlags |= 0x8000;
    for (i = 0; i < 2; i++) {
        if (gBoxes[1 - i].kind != 0xFF) {
            {
                s32 base = 2;

                if (gBoxes[1 - i].kind == 0) {
                    base = 0;
                }
                render.page = base + gMsgTextPage;
            }
            render.width = 0x200;
            render.texture = gTextTexList;
            render.height = 0x80;
            render.x = 0x1E8;
            render.y = 0x68;
            render.stride = 0x200;
            render.text = &blank;
            TextDrawChar(&render);
            break;
        }
    }
    gTextFlags &= 0x7FFF;
}
