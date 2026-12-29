#include "common.h"
#include "ending_text.h"


extern u16 D_0017FAD2;
extern u8 gTextHalfWidth;
extern u8 *gTextWork;
extern u8 *D_00182878;

extern u8 FontIsHalfWidth(u16);
extern void FontGlyphMargins(u16 *, s32 *, s32 *);
extern void TextUploadRect(TextDraw *);
extern void TextFill(u8 *, u16, s32);
extern void FontDrawGlyph(u16, s32, s32, s32);

void TextRenderSjisString(TextDraw *draw, s32 count) {
    s32 n = 0;
    s32 x = 0;
    s32 line = 0;
    u8 *text = draw->text;
    u16 code;
    s32 left;
    s32 width;
    s32 total;

    if (D_0017FAD2 & 2) {
        TextFill(D_00182878, 0, draw->pitch * 0x30);
    } else {
        TextFill(gTextWork, 0, draw->pitch * 0x30);
    }
    if (text == NULL) {
        TextUploadRect(draw);
        return;
    }
    if (count > 0) do {
        if (text[1] >= 0xF0) {
            code = text[1];
            code = text[0] + (code << 8);
            text += 2;
        } else {
            if (text[0] < 0x20) {
                break;
            }
            if (text[1] == 0) {
                code = text[0];
                text += 2;
            } else {
                code = text[0];
                text++;
            }
        }
        FontGlyphMargins(&code, &left, &width);
        if (x != 0) {
            x -= left;
        }
        if (D_0017FAD2 & 2) {
            FontDrawGlyph(code, draw->pitch, x * 0xC + draw->x, 0);
        } else {
            FontDrawGlyph(code, draw->pitch, x + line * 0xC, 0);
        }
        gTextHalfWidth = FontIsHalfWidth(code);
        if (gTextHalfWidth == 0) {
            total = left + width;
            n += 2;
            if ((u32)(total + 3) >= 0x1A) {
                x += 0x18;
                goto wrapped;
            }
        } else {
            total = left + width;
            n++;
            if ((u32)(total + 3) >= 0xE) {
                x += 0xE;
                goto wrapped;
            }
        }
        {
            s32 next = x + 3;

            x = next + total;
        }
    wrapped:
        if (text[0] == 0xD && text[1] == 7) {
            text += 2;
            line++;
        }
    } while (n < count);
    if (D_0017FAD2 & 2) {
        draw->x = 0;
    }
    TextUploadRect(draw);
}
