/* PARKED: score 421, 520 bytes against the disc's 504. Close in shape; the
 * order the box is set up in and the registers of the measuring loop differ. */
#include "common.h"

typedef struct {
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 u;
    s32 v;
    s32 stride;
    u8 *text;
} Box;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 x;
    u16 row;
} Pen;

extern Pen D_00236CE8;
extern u8 gMsgWideFont;

s32 FontIsHalfWidth(u16 code);
void FontGlyphMargins(u16 *code, s32 *left, s32 *right);
void TextUploadRect(Box *box);
void FontDrawGlyph(u16 code, s32 stride, s32 x, s32 y);

u8 *func_0019F308(Box *box) {
    u16 code;
    s32 left;
    s32 right;
    s32 glyphs = 0;
    u8 *p;
    Pen *pen = &D_00236CE8;

    p = box->text;
    box->width = 0x18;
    box->height = 0x18;
    box->stride = 0x200;
    for (glyphs = 0; glyphs < 2; glyphs++) {
        if (p[1] >= 0xF0) {
            code = p[1];
            code = p[0] + (code << 8);
            p += 2;
        } else {
            code = p[0];
            p++;
        }
        FontGlyphMargins(&code, &left, &right);
        if (D_00236CE8.x != 0) {
            D_00236CE8.x -= left;
        }
        box->u = D_00236CE8.x;
        box->v = D_00236CE8.row * 0xC;
        FontDrawGlyph(code, 0x200, box->u, box->v);
        gMsgWideFont = FontIsHalfWidth(code);
        D_00236CE8.x = 0;
        if (gMsgWideFont == 0) {
            if (left + right + 3 >= 0x1AU) {
                D_00236CE8.x += 0x18;
            } else {
                D_00236CE8.x += (s16)(left + right + 3);
            }
        } else {
            if (left + right + 3 >= 0xEU) {
                D_00236CE8.x += 0xE;
            } else {
                D_00236CE8.x += (s16)(left + right + 3);
            }
        }
        if (*p == 0x1F) {
            p++;
            D_00236CE8.row += 2;
        }
        if (*p < 0x20) {
            break;
        }
    }
    box->width = 0x1F8;
    box->height = 0x4A;
    box->u = 0;
    box->v = 0;
    TextUploadRect(box);
    return p;
}
