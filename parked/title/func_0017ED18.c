// Parked: score 120.
#include "common.h"

typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 w;
    s32 h;
    s32 x;
    s32 y;
    s32 row;
    u8 *text;
} Text17ED18;
extern u16 D_00187B76;
extern u8 gTextHalfWidth;
extern s32 titleTextWork;
extern s32 D_0018BA94;
extern u8 FontIsHalfWidth(u16);
extern void TextUploadRect(Text17ED18 *);
extern void TextFill(s32, s32, s32);
extern void FontDrawGlyph(s32, s32, s32, s32);

void TextRenderString(Text17ED18 *r, s32 n) {
    s32 line = 0;
    s32 col = 0;
    u8 *p = r->text;
    u16 code;
    s32 zero;
    u64 hi;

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
        zero = 0;
        do {
            hi = p[1];
            if (hi >= 0xF0) {
                code = hi;
                code = p[zero] + (code << 8);
                p += 2;
            } else
                if (p[zero] >= 0x20) {
                code = *(p++);
            } else {
                break;
            }
            if (D_00187B76 & 2) {
                FontDrawGlyph(code, r->row, (col * 0xC) + r->x, zero);
            } else {
                FontDrawGlyph(code, r->row, (col + line) * 0xC, zero);
            }
            gTextHalfWidth = FontIsHalfWidth(code);
            if (!gTextHalfWidth) {
                col += 2;
            } else {
                col++;
            }
            if ((p[zero] == 0xD) && (p[1] == 7)) {
                p += 2;
                line++;
            }
        }
        while (col < n);
    }
    if (D_00187B76 & 2) {
        r->x = zero;
    }
    TextUploadRect(r);
}
