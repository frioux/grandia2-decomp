/*
 * Rendering strings into a text box: Shift-JIS, fixed pitch and proportional.
 */
#include "common.h"
#include "field_msg.h"
#include "field_text.h"

extern s32 gTextWork;
extern s32 gTextSideBitmap;
extern s32 gTextLineBitmap;
extern u8 gMsgWideFont;
extern u16 gTextFlags;

void TextFill(s32 texture, s32 value, s32 size);
void FontDrawGlyph(u16 code, s32 stride, s32 x, s32 y);
void FontCodeFromSjis(u16 *glyph, u16 *sjis);
u8 FontIsHalfWidth(u16 code);
void FontGlyphMargins(u16 *code, s32 *left, s32 *right);

/* Draws a line of Shift-JIS text with proportional spacing. */
void TextDrawSjisProportional(u8 *text, void *texture, s32 page, s32 width) {
    TextRect rect;
    u16 glyph;
    u16 sjis;
    s32 left;
    s32 right;
    s32 x = 0;

    if (text != NULL) {
        TextFill(gTextWork, 0, 0x20000);
        TextFill(gTextSideBitmap, 0, 0x2000);
        while (*text != 0) {
            if ((u8)(*text + 0x7F) < 0x1F || (u8)(*text + 0x20) < 0x1D) {
                sjis = *text++ << 8;
                sjis += *text++;
            } else {
                sjis = *text++ << 8;
                sjis += 0x20;
            }
            FontCodeFromSjis(&glyph, &sjis);
            FontGlyphMargins(&glyph, &left, &right);
            if (x != 0) {
                x -= left;
            }
            FontDrawGlyph(glyph, width, x, 0);
            gMsgWideFont = FontIsHalfWidth(glyph);
            if (gMsgWideFont == 0) {
                if ((u32)(left + right + 3) >= 26) {
                    x += 24;
                } else {
                    x += 3 + (left + right);
                }
            } else {
                if ((u32)(left + right + 3) >= 14) {
                    x += 14;
                } else {
                    x += 3 + (left + right);
                }
            }
        }
        rect.texture = texture;
        rect.page = page;
        rect.height = 24;
        rect.width = width;
        rect.stride = width;
        rect.x = 0;
        rect.y = 0;
        TextUploadRect(&rect);
    }
}

/* The three take the text and target of the request and at most `length`
 * columns, a two-byte character being two. Leading spaces are dropped; 0xD 7
 * is a line break. */
/* Fixed pitch. */
void TextRenderString(TextRender *render, s32 length) {
    u8 *p = render->text;
    s32 count = 0;
    s32 newlines = 0;
    u16 code;

    if (gTextFlags & 2) {
        TextFill(gTextLineBitmap, 0, render->stride * 0x30);
    } else {
        TextFill(gTextWork, 0, render->stride * 0x30);
    }
    if (p == NULL) {
        TextUploadRect((TextRect *)render);
        return;
    }
    while (p[0] == ' ' && p[1] < 0xF0) {
        p++;
        length--;
        if (length <= 0) {
            break;
        }
    }
    if (length > 0) do {
        if (p[1] >= 0xF0 && count + 1 < length) {
            code = p[1];
            code = p[0] | (code << 8);
            p += 2;
        } else {
            if (p[0] < ' ') {
                break;
            }
            code = p[0];
            if (p[1] == 0) { /* TextRenderSjisString skips the terminator here */
                p++;
            } else {
                p++;
            }
        }
        if (gTextFlags & 2) {
            FontDrawGlyph(code, render->stride, count * 12 + render->x, 0);
        } else {
            FontDrawGlyph(code, render->stride, (count + newlines) * 12, 0);
        }
        gMsgWideFont = FontIsHalfWidth(code);
        if (gMsgWideFont == 0) {
            count += 2;
        } else {
            count++;
        }
        if (p[0] == 0xD && p[1] == 7) {
            p += 2;
            newlines++;
        }
    } while (count < length);
    if (gTextFlags & 2) {
        render->x = 0;
    }
    TextUploadRect((TextRect *)render);
}

/* Proportional: each character is as wide as its glyph and 3 more. A '|' takes
 * a column but is not drawn. */
void TextRenderSjisString(TextRender *render, s32 length) {
    u8 *p = render->text;
    s32 count = 0;
    s32 x = 0;
    s32 newlines = 0;
    u16 code;
    s32 left;
    s32 right;

    if (gTextFlags & 2) {
        TextFill(gTextLineBitmap, 0, render->stride * 0x30);
    } else {
        TextFill(gTextWork, 0, render->stride * 0x30);
    }
    if (p == NULL) {
        TextUploadRect((TextRect *)render);
        return;
    }
    while (p[0] == ' ' && p[1] < 0xF0) {
        p++;
        length--;
        if (length <= 0) {
            break;
        }
    }
    if (length > 0) {
        do {
            if (p[1] >= 0xF0 && count + 1 < length) {
                code = p[1];
                code = p[0] + (code << 8);
                p += 2;
            } else {
                if (p[0] < ' ') {
                    break;
                }
                if (p[1] == 0) {
                    code = p[0];
                    p += 2;
                } else {
                    code = p[0];
                    p++;
                }
            }
            if (code == '|') {
                count++;
                continue;
            }
            FontGlyphMargins(&code, &left, &right);
            if (x != 0) {
                x -= left;
            }
            if (gTextFlags & 2) {
                FontDrawGlyph(code, render->stride, x * 12 + render->x, 0);
            } else {
                FontDrawGlyph(code, render->stride, x + newlines * 12, 0);
            }
            gMsgWideFont = FontIsHalfWidth(code);
            if (gMsgWideFont == 0) {
                count += 2;
                if ((u32)(left + right + 3) >= 26) {
                    x += 24;
                } else {
                    x += left + right + 3;
                }
            } else {
                count++;
                if ((u32)(left + right + 3) >= 14) {
                    x += 14;
                } else {
                    x += left + right + 3;
                }
            }
            if (p[0] == 0xD && p[1] == 7) {
                p += 2;
                newlines++;
            }
        } while (count < length);
    }
    if (gTextFlags & 2) {
        render->x = 0;
    }
    TextUploadRect((TextRect *)render);
}

/* Proportional, in two columns: the text goes on at x 240 after the last word
 * that ends before it. */
void TextRenderProportionalString(TextRender *render, s32 length) {
    u8 *p = render->text;
    u8 *ahead = p;
    s32 count = 0;
    s32 x = 0;
    s32 newlines = 0;
    u8 wrap;
    s32 skipping;
    char unused[80];
    u16 code;
    s32 left;
    s32 right;

    if (gTextFlags & 2) {
        TextFill(gTextLineBitmap, 0, render->stride * 0x30);
    } else {
        TextFill(gTextWork, 0, render->stride * 0x30);
    }
    if (p == NULL) {
        TextUploadRect((TextRect *)render);
        return;
    }
    while (p[0] == ' ' && p[1] < 0xF0) {
        p++;
        length--;
        if (length <= 0) {
            break;
        }
    }
    wrap = 0;
    if (length > 0) {
        do {
            if (p[1] >= 0xF0 && count + 1 < length) {
                code = ahead[1];
                code = ahead[0] + (code << 8);
                p++;
                ahead++;
            } else {
                if (ahead[0] < ' ') {
                    break;
                }
                if (ahead[1] == 0) {
                    code = ahead[0];
                    ahead += 2;
                } else {
                    code = ahead[0];
                    ahead++;
                }
            }
            FontGlyphMargins(&code, &left, &right);
            gMsgWideFont = FontIsHalfWidth(code);
            if (code == ' ' && x < 240) {
                wrap = count;
            }
            if (x != 0) {
                x -= left;
            }
            if (gMsgWideFont == 0) {
                count += 2;
                if ((u32)(left + right + 3) >= 26) {
                    x += 24;
                } else {
                    x += left + right + 3;
                }
            } else {
                count++;
                if ((u32)(left + right + 3) >= 14) {
                    x += 14;
                } else {
                    x += left + right + 3;
                }
            }
            if (code == '|') {
                wrap = count;
                break;
            }
            if (code == ' ' || code == '/' || (code == '-' && (ahead[0] < '0' || ahead[0] > '9'))) {
                if (x >= 240) {
                    break;
                }
                wrap = count;
            }
        } while (count < length);
    }

    count = 0;
    x = 0;
    skipping = 0;
    if (count < length) {
        do {
            if (p[1] >= 0xF0 && count + 1 < length) {
                code = p[1];
                code = p[0] + (code << 8);
                p += 2;
            } else {
                if (p[0] < ' ') {
                    break;
                }
                if (p[1] == 0) {
                    code = p[0];
                    p += 2;
                } else {
                    code = p[0];
                    p++;
                }
            }
            FontGlyphMargins(&code, &left, &right);
            gMsgWideFont = FontIsHalfWidth(code);
            if (count >= wrap && x < 240) {
                x = 240;
            }
            if (code == '|') {
                x = 240;
                skipping ^= 1;
                continue;
            }
            if (skipping == 1) {
                continue;
            }
            if (code == ' ' && x == 240) {
                count++;
                continue;
            }
            if (x != 0 && x != 240) {
                x -= left;
            }
            if (gTextFlags & 2) {
                FontDrawGlyph(code, render->stride, x * 12 + render->x, 0);
            } else {
                FontDrawGlyph(code, render->stride, x + newlines * 12, 0);
            }
            if (gMsgWideFont == 0) {
                count += 2;
                if ((u32)(left + right + 3) >= 26) {
                    x += 24;
                } else {
                    x += left + right + 3;
                }
            } else {
                count++;
                if ((u32)(left + right + 3) >= 14) {
                    x += 14;
                } else {
                    x += left + right + 3;
                }
            }
            if (p[0] == 0xD && p[1] == 7) {
                p += 2;
                newlines++;
            }
        } while (count < length);
    }
    if (gTextFlags & 2) {
        render->x = 0;
    }
    TextUploadRect((TextRect *)render);
}
