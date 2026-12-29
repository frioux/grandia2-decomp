#include "common.h"
#include "ending_text.h"


extern u8 gTextHalfWidth;
extern s32 gTextWork;
extern s32 gTextTileMap;
void FontCodeFromSjis(u16 *, u16 *);
u8 FontIsHalfWidth(u16);
void FontGlyphMargins(u16 *, s32 *, s32 *);
void TextUploadRect(TextDraw *);
void TextFill(s32, s32, s32);
void FontDrawGlyph(u16, s32, s32, s32);

void TextDrawSjisProportional(u8 *p, s32 image, s32 line, s32 pitch) {
    TextDraw draw;
    u16 code;
    u16 glyph;
    s32 left;
    s32 width;
    s32 x = 0;

    if (p != 0) {
        TextFill(gTextWork, 0, 0x20000);
        TextFill(gTextTileMap, 0, 0x2000);
        while (*p != 0) {
            if ((u8)(*p + 0x7F) < 0x1F || (u8)(*p + 0x20) < 0x1D) {
                glyph = *p++ << 8;
                glyph += *p++;
            } else {
                glyph = *p++ << 8;
                glyph += 0x20;
            }
            FontCodeFromSjis(&code, &glyph);
            FontGlyphMargins(&code, &left, &width);
            if (x != 0) {
                x -= left;
            }
            FontDrawGlyph(code, pitch, x, 0);
            gTextHalfWidth = FontIsHalfWidth(code);
            if (gTextHalfWidth == 0) {
                if ((u32)(left + width + 3) >= 0x1A) {
                    x += 0x18;
                } else {
                    x += 3 + (left + width);
                }
            } else {
                if ((u32)(left + width + 3) >= 0xE) {
                    x += 0xE;
                } else {
                    x += 3 + (left + width);
                }
            }
        }
        draw.image = (void *)image;
        draw.line = line;
        draw.height = 0x18;
        draw.width = pitch;
        draw.pitch = pitch;
        draw.x = 0;
        draw.y = 0;
        TextUploadRect(&draw);
    }
}
