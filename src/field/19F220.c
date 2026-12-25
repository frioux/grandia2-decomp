#include "common.h"
#include "field_msg.h"
#include "field_text.h"

void func_001A0908(u16 code, s32 stride, s32 x, s32 y);
void func_0019EEA0(TextRender *render);

/* Draws one character at the window's cursor. */
void func_0019F220(TextRender *r) {
    r->width = 0x18;
    r->height = 0x18;
    r->x = gWin.x;
    r->y = gWin.line * 12;
    r->stride = 0x200;
    func_001A0908(*(u16 *)r->text, 0x200, r->x, r->y);
    r->x = 0;
    r->y = 0;
    r->width = 0x1F8;
    r->height = 0x4A;
    func_0019EEA0(r);
}
