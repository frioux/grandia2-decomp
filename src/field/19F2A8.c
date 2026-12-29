#include "common.h"
#include "field_msg.h"
#include "field_text.h"

extern u8 gMsgWideFont;

u8 FontIsHalfWidth(u16 code);
void FontGlyphMargins(u16 *code, s32 *left, s32 *right);
void FontDrawGlyph(u16 code, s32 stride, s32 x, s32 y);

void TextDrawChar(TextRender *r) {
    r->width = 0x18;
    r->height = 0x18;
    FontDrawGlyph(*(u16 *)r->text, 0x200, r->x, r->y);
    r->x = 0;
    r->y = 0;
    r->width = 0x1F8;
    r->height = 0x4A;
    TextUploadRect((TextRect *)r);
}

/* Draws the next character or two at the message window's cursor and returns
 * where the text goes on. */
u8 *TextDrawNextTwo(TextRender *render) {
    u8 *p = render->text;
    s32 i;
    u16 code;
    s32 left;
    s32 right;

    render->width = 0x18;
    render->height = 0x18;
    render->stride = TEXT_STRIDE;
    for (i = 0; i < 2; i++) {
        if (p[1] >= 0xF0) {
            code = p[1];
            code = p[0] + (code << 8);
            p += 2;
        } else {
            code = *p++;
        }
        FontGlyphMargins(&code, &left, &right);
        if (gWin.x != 0) {
            gWin.x -= left;
        }
        render->x = gWin.x;
        render->y = gWin.line * 12;
        FontDrawGlyph(code, TEXT_STRIDE, render->x, render->y);
        gMsgWideFont = FontIsHalfWidth(code);
        if (gMsgWideFont == 0) {
            gWin.x = (u32)(left + right + 3) >= 26 ? gWin.x + 24 : gWin.x + 3 + (left + right);
        } else {
            gWin.x = (u32)(left + right + 3) >= 14 ? gWin.x + 14 : gWin.x + 3 + (left + right);
        }
        if (*p == 0x1F) {
            p++;
            gWin.x = 0;
            gWin.line += 2;
        }
        if (*p < 0x20) {
            break;
        }
    }
    render->width = 0x1F8;
    render->height = 0x4A;
    render->x = 0;
    render->y = 0;
    TextUploadRect((TextRect *)render);
    return p;
}
