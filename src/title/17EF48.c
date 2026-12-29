#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 w;
    s32 h;
    s32 x;
    s32 y;
    s32 row;
    u8 *text;
} Text17EF48;

extern u16 D_00187B76;
extern u8 gTextHalfWidth;
extern s32 titleTextWork;
extern s32 D_0018BA94;
extern u8 FontIsHalfWidth(u16);
extern void FontGlyphMargins(u16 *, s32 *, s32 *);
extern void TextUploadRect(Text17EF48 *);
extern void TextFill(s32, s32, s32);
extern void FontDrawGlyph(s32, s32, s32, s32);

/* A glyph is followed by three pixels of space. */
static inline s32 gap(s32 v) {
    return v + 3;
}

void TextRenderSjisString(Text17EF48 *r, s32 n) {
    u16 code;
    s32 width;
    s32 line = 0;
    s32 left;
    s32 x = 0;
    s32 count = 0;
    u8 *p = r->text;

    if (D_00187B76 & 2) {
        TextFill(D_0018BA94, 0, r->row * 0x30);
    } else {
        TextFill(titleTextWork, 0, r->row * 0x30);
    }
    if (p == NULL) {
        TextUploadRect(r);
        return;
    }
    while ((p[0] == 0x20) && (p[1] < 0xF0)) {
        p++;
        if ((--n) <= 0) {
            break;
        }
    }
    if (n > 0) {
        do {
            if (p[1] >= 0xF0) {
                code = p[1];
                code = p[0] + (code << 8);
                p += 2;
            } else if (p[0] >= 0x20) {
                if (p[1] == 0) {
                    code = *p;
                    p += 2;
                } else {
                    code = *p;
                    p++;
                }
            } else {
                break;
            }
            FontGlyphMargins(&code, &left, &width);
            if (x != 0) {
                x -= left;
            }
            if (D_00187B76 & 2) {
                FontDrawGlyph(code, r->row, (x * 0xC) + r->x, 0);
            } else {
                FontDrawGlyph(code, r->row, x + (line * 0xC), 0);
            }
            gTextHalfWidth = FontIsHalfWidth(code);
            if (!gTextHalfWidth) {
                count += 2;
                if ((u32)gap(left + width) >= 0x1A) {
                    x += 0x18;
                } else {
                    x = gap(x) + (left + width);
                }
            } else {
                count++;
                if ((u32)gap(left + width) >= 0xE) {
                    x += 0xE;
                } else {
                    x = gap(x) + (left + width);
                }
            }
            if ((p[0] == 0xD) && (p[1] == 7)) {
                p += 2;
                line++;
            }
        } while (count < n);
    }
    if (D_00187B76 & 2) {
        r->x = 0;
    }
    TextUploadRect(r);
}
