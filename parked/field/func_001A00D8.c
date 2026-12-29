/* Not matching yet: score 770 (1136 bytes, as the disc; an unused 80-byte local gives the frame). Differences left:
 * register allocation (which constant and address are kept in s6/s8) and the
 * temporaries of the width sum, as in TextRenderSjisString. */
#include "common.h"
#include "field_text.h"

extern u16 D_00237292;
extern s32 gTextWork;
extern s32 D_00236E80;
extern u8 gMsgWideFont[];

void TextFill(s32 texture, s32 value, s32 size);
void FontDrawGlyph(u16 code, s32 stride, s32 x, s32 y);
s32 FontIsHalfWidth(u16 code);
void FontGlyphMargins(u16 *code, s32 *left, s32 *right);
void TextUploadRect(TextRender *render);

void TextRenderProportionalString(TextRender *render, s32 length) {
    u8 unused[80];
    u16 code;
    s32 left;
    s32 right;
    s32 width;
    u32 c;
    s32 count = 0;
    s32 column = 0;
    s32 row = 0;
    s32 wrap;
    s32 inside;
    u8 *p = render->text;
    u8 *q = p;

    if (D_00237292 & 2) {
        TextFill(D_00236E80, 0, render->stride * 0x30);
    } else {
        TextFill(gTextWork, 0, render->stride * 0x30);
    }
    if (p == NULL) {
        TextUploadRect(render);
        return;
    }
    while (p[0] == 0x20 && p[1] < 0xF0) {
        length--;
        p++;
        if (length <= 0) {
            break;
        }
    }
    /* first pass: find the character to wrap before. It tests p[1] but reads
     * from q, and only moves p on a two-byte character, as the disc does */
    wrap = 0;
    if (length > 0) {
        do {
            if (p[1] >= 0xF0 && count + 1 < length) {
                code = q[1];
                p++;
                c = q[0] + (code << 8);
                q++;
            } else {
                if (q[0] < 0x20) {
                    break;
                }
                c = q[0];
                if (q[1] == 0) {
                    q += 2;
                } else {
                    q++;
                }
            }
            code = c;
            FontGlyphMargins(&code, &left, &right);
            gMsgWideFont[0] = FontIsHalfWidth(code);
            if (code == 0x20) {
                if (column <= 0xEF) {
                    wrap = count & 0xFF;
                }
            }
            do {
            } while (0);
            if (column != 0) {
                column -= left;
            }
            if (gMsgWideFont[0] == 0) {
                width = left + right;
                count += 2;
                if ((u32) (width + 3) >= 0x1A) {
                    column += 0x18;
                } else {
                    column = column + 3 + width;
                }
            } else {
                width = left + right;
                count++;
                if ((u32) (width + 3) >= 0xE) {
                    column += 0xE;
                } else {
                    column = column + 3 + width;
                }
            }
            if (code == 0x7C) {
                wrap = count & 0xFF;
                break;
            }
            if (code == 0x20 || code == 0x2F || (code == 0x2D && (u32) (q[0] - 0x30) >= 0xA)) {
                if (column >= 0xF0) {
                    break;
                }
                wrap = count & 0xFF;
            }
        } while (count < length);
    }

    /* second pass: draw */
    count = 0;
    column = 0;
    inside = 0;
    if (count < length) {
        do {
            if (p[1] >= 0xF0 && count + 1 < length) {
                code = (*(volatile __typeof__(p[1]) *) &(p[1]));
                c = p[0] + (code << 8);
                p += 2;
            } else {
                if (p[0] < 0x20) {
                    break;
                }
                c = p[0];
                if (p[1] == 0) {
                    p += 2;
                } else {
                    p++;
                }
            }
            code = c;
            FontGlyphMargins(&code, &left, &right);
            gMsgWideFont[0] = FontIsHalfWidth(code);
            if (count >= wrap) {
                if (column <= 0xEF) {
                    column = 0xF0;
                }
            }
            if (code == 0x7C) {
                column = 0xF0;
                inside ^= 1;
            } else if (inside != 1) {
                if (code == 0x20 && column == 0xF0) {
                    count++;
                } else {
                    if (column != 0 && column != 0xF0) {
                        column -= left;
                    }
                    if (D_00237292 & 2) {
                        FontDrawGlyph(code, render->stride, column * 0xC + render->x, 0);
                    } else {
                        FontDrawGlyph(code, render->stride, column + row * 0xC, 0);
                    }
                    if (gMsgWideFont[0] == 0) {
                        width = left + right;
                        count += 2;
                        if ((u32) (width + 3) >= 0x1A) {
                            column += 0x18;
                        } else {
                            column = column + 3 + width;
                        }
                    } else {
                        width = left + right;
                        count++;
                        if ((u32) (width + 3) >= 0xE) {
                            column += 0xE;
                        } else {
                            column = column + 3 + width;
                        }
                    }
                    if (p[0] == 0xD && p[1] == 7) {
                        p += 2;
                        row++;
                    }
                }
            }
        } while (count < length);
    }
    if (D_00237292 & 2) {
        render->x = 0;
    }
    TextUploadRect(render);
}
