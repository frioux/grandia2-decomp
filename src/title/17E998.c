#include "common.h"

typedef struct {
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Box;

extern s32 titleTextWork;
extern s32 gTextTileMap;
extern u8 gTextHalfWidth;

void TextFill(s32 texture, s32 value, s32 size);
void FontCodeFromSjis(u16 *glyph, u16 *sjis);
void FontDrawGlyph(u16 glyph, s32 width, s32 x, s32 y);
s32 FontIsHalfWidth(u16 code);
void TextUploadRect(Box *box);

/* Draws a line of Shift-JIS text. */
void TextDrawSjis(u8 *text, s32 x, s32 y, s32 width) {
    s32 column = 0;

    if (text != NULL) {
        u16 glyph;
        u16 code;
        Box box;

        TextFill(titleTextWork, 0, 0x20000);
        TextFill(gTextTileMap, 0, 0x2000);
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
            gTextHalfWidth = FontIsHalfWidth(glyph);
            if (gTextHalfWidth == 0) {
                column += 2;
            } else {
                column += 1;
            }
        }
        box.x = x;
        box.y = y;
        box.height = 0x18;
        box.width = width;
        box.unk18 = width;
        box.unk10 = 0;
        box.unk14 = 0;
        TextUploadRect(&box);
    }
}
