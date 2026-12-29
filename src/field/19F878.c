#include "common.h"
#include "field_text.h"

extern s32 gTextWork;
extern s32 gTextSideBitmap;
extern u8 gMsgWideFont;

void TextFill(s32 texture, s32 value, s32 size);
void FontCodeFromSjis(u16 *glyph, u16 *sjis);
void FontDrawGlyph(u16 glyph, s32 width, s32 x, s32 y);
s32 FontIsHalfWidth(u16 code);

/* Draws a line of Shift-JIS text. */
void TextDrawSjis(u8 *text, void *texture, s32 page, s32 width) {
    s32 column = 0;

    if (text != NULL) {
        u16 glyph;
        u16 code;
        TextRect rect;

        TextFill(gTextWork, 0, 0x20000);
        TextFill(gTextSideBitmap, 0, 0x2000);
        while (*text != 0) {
            if ((u8)(*text + 0x7F) < 0x1F || (u8)(*text + 0x20) < 0x1D) {
                code = *text++ << 8;
                code += *text++;
            } else {
                code = *text++ << 8;
                code += 0x20;
            }
            FontCodeFromSjis(&glyph, &code);
            FontDrawGlyph(glyph, width, column * 0xC, 0);
            gMsgWideFont = FontIsHalfWidth(glyph);
            if (gMsgWideFont == 0) {
                column += 2;
            } else {
                column += 1;
            }
        }
        rect.texture = texture;
        rect.page = page;
        rect.height = 0x18;
        rect.width = width;
        rect.stride = width;
        rect.x = 0;
        rect.y = 0;
        TextUploadRect(&rect);
    }
}
