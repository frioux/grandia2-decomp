/* Lays out one page of a box. */
#include "common.h"
#include "field_msg.h"

typedef struct {
    s32 image;
    s32 dest;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 limit;
    u8 *text;
} Box;

extern u8 gMsgWideFont;
extern u8 gMsgTextColor;

s32 FontIsHalfWidth(u16 code);
void FontGlyphMargins(u16 *code, s32 *left, s32 *right);
void TextUploadRect(Box *box);
void FontDrawGlyph(u16 code, s32 stride, s32 x, s32 y);

u8 *TextDrawPage(Box *box, s32 small) {
    int three;
    u16 code;
    s32 left;
    s32 right;
    u8 *p;

    box->width = 0x1F8;
    box->height = 0x80;
    box->limit = 0x200;
    p = box->text;
    if (gWin.flags & 0x2000) {
        box->x = (p[-1] & 3) * 2;
    } else {
        box->x = 0;
    }
    box->y = 0;
    if (gWin.flags & WIN_CHOICE) {
        if ((gWin.line >> 1) == gWin.choice) {
            gMsgTextColor = 0xEF;
        } else {
            gMsgTextColor = 0xF;
        }
    }
    do {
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
        three = 3; /* a variable: the codegen depends on it */
        FontDrawGlyph(code, 0x200, gWin.x + box->x, gWin.line * 0xC);
        gMsgWideFont = FontIsHalfWidth(code);
        if (gMsgWideFont == 0) {
            gWin.x = (u32)(left + right + 3) >= 0x1A ? gWin.x + 0x18 : gWin.x + ((u16)left + (u16)right) + three;
        } else {
            gWin.x = (u32)(left + right + three) >= 0xE ? gWin.x + 0xE : gWin.x + ((u16)left + (u16)right) + three;
        }
        if (*p == 0x1F) {
            p++;
            gWin.x = 0;
            gWin.line += 2;
            if (small != 0) {
                if ((gWin.line >> 1) == gWin.choice) {
                    gMsgTextColor = 0xEF;
                } else {
                    gMsgTextColor = 0xF;
                }
            }
        }
        switch (*p) {
        case 0x1A:
            gWin.flags |= WIN_PAGE_DONE;
            break;
        case 0x17:
            gWin.flags |= WIN_PAGE_DONE;
            break;
        case 0:
            gWin.flags |= WIN_PAGE_DONE;
            break;
        default:
            if (*p < 0x20) {
                gWin.flags |= WIN_PAUSE;
                if (small == 0) {
                    if (*p == 0xB || *p == 0x1C || *p == 0x1D || *p == 0x1E) {
                        gWin.flags |= WIN_LAYOUT;
                    }
                    if (*p == 5) {
                        gWin.flags |= WIN_LAYOUT;
                    }
                    if (*p == 0x18) {
                        gWin.flags |= WIN_LAYOUT;
                    }
                    if (*p == 0x1B) {
                        gWin.flags |= WIN_LAYOUT;
                    }
                    if (*p == 0xD) {
                        gWin.flags |= WIN_LAYOUT;
                    }
                }
            }
            break;
        }
    } while (!(*(s32 *)&gWin & 0xA0000));
    TextUploadRect(box);
    return p;
}
