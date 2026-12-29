/*
 * The text buffers and drawing text in them.
 */
#include "common.h"
#include "slots.h"
#include "field_draw.h"
#include "field_msg.h"
#include "field_text.h"

#define njSetTextureFn ((s32 (*)(void *))*(s32 *)njSetTextureSlot)
#define texLoadPart ((s32 (*)(s32, s32, s32, Transfer *))*(s32 *)njReLoadRectangleTexturePartNumSlot)

typedef struct {
    s32 width;
    s32 height;
    s32 srcX;
    s32 srcY;
    s32 dstX;
    s32 dstY;
    s32 bufWidth;
} Transfer;

extern u8 *gTextWork; /* the text's working memory */
extern u8 *gTextSideBitmap;
extern u8 *gTextLineBitmap;
extern u8 gMsgTextColor;
extern u8 *gTextLineBitmapEnd;
extern s32 gFontGlyphData;
extern u16 *gFontCharCodes; /* character codes by number */
extern u8 (*gFontGlyphMargins)[2]; /* a left and right margin per glyph */
extern u8 gMsgWideFont;   /* the text is single byte */
extern s32 gFontCharCount;
extern s32 gTextTexList;
extern s32 gTextMapUseSide;
extern u16 gTextFlags;

void TextFill(void *dst, u16 value, s32 size);
void FieldHeapFree(s32 buffer);
void TextMapSet(s32 x, s32 y, s32 width, s32 cell);
void FontDrawGlyph(u16 code, s32 stride, s32 x, s32 y);

s32 FontIsHalfWidth(s32 code);
void FontGlyphMargins(u16 *code, s32 *left, s32 *right);
void FontCodeFromSjis(u16 *glyph, u16 *sjis);

void TextInit(void) {
    gTextSideBitmap = gTextWork + 0x20000;
    gTextLineBitmap = gTextSideBitmap + 0x2000;
    gTextLineBitmapEnd = gTextLineBitmap + 0x8000;
    TextFill(gTextWork, 0, 0x20000);
    TextFill(gTextSideBitmap, 0, 0x2000);
    TextFill(gTextLineBitmap, 0, 0x8000);
    gMsgTextColor = 0xF;
}

/* frees the text bitmap, and the font too when `font` is set */
void TextFree(s32 font) {
    if (font != 0) {
        FieldHeapFree(gFontGlyphData);
        FieldHeapFree((s32)gFontCharCodes);
        FieldHeapFree(gFontGlyphMargins);
    }
    FieldHeapFree(gTextWork);
}

/* The font code of the character at `text`; returns which font it is in. */
s32 FontCodeFromChar(u16 *out, u16 *text) {
    u16 code;
    s32 font;
    if ((*text) >= 0x100) {
        u16 wide = 0xD0;
        code = ((((*text) & 0xF00) >> 8) + 1) * wide;
        font = (u16) (code + 0xFFE0);
        code = ((*text) & 0xFF) + font;
    } else {
        code = *text;
    }
    if (gMsgWideFont == 0) {
        *out = gFontCharCodes[code];
        if ((*out) <= 0x889E) {
            font = 2;
        } else {
            font = ((*out) <= 0x989E) ? 3 : 4;
        }
    } else {
        *out = code;
        font = 1;
    }
    return font;
}

void FontCodeFromSjis(u16 *out, u16 *in) {
    s32 i;

    *out = 0xF030;
    for (i = 0; i < gFontCharCount && gFontCharCodes[i] != 0; i++) {
        if (*in == gFontCharCodes[i]) {
            if (i < 0xD0) {
                *out = i + 0x20;
            } else {
                *out = (((i - 0xD0) / 0xD0 + 0xF0) << 8) | (i % 0xD0 + 0x20);
            }
            return;
        }
    }
}

void TextClear(void) {
    TextFill(gTextWork, 0, 0x20000);
    TextFill(gTextSideBitmap, 0, 0x2000);
}

/* copies both text bitmaps to their textures, from texture `page` on */
void TextUpload(s32 page) {
    (*(s32 (**)(s32 *))njSetTextureSlot)(&gTextTexList);
    (*(s32 (**)(s32, s32, s32, s32))njReLoadTextureNumSlot)(page, gTextWork, NJD_TEXATTR_TYPE_MEMORY, 0);
    if (EvtScnrFlagGet(0x8DF) != 0) {
        njReLoadTextureNum(page + 2, gTextSideBitmap, NJD_TEXATTR_TYPE_MEMORY, 0);
        return;
    }
    njReLoadTextureNum(page + 6, gTextSideBitmap, NJD_TEXATTR_TYPE_MEMORY, 0);
}

s32 FontIsHalfWidth(s32 code) {
    return (u32) (code & 0xFFFF) < 0x100U;
}

/* Returns the blank columns on each side of the glyph of `code`. */
void FontGlyphMargins(u16 *code, s32 *left, s32 *right) {
    s32 glyph;
    s32 base;

    if (*code >= 0x100) {
        u16 wide = 0xD0;

        glyph = (((*code & 0xF00) >> 8) + 1) * wide;
        base = 0x20;
        base = glyph - base;
        glyph = base + (*code & 0xFF);
    } else {
        glyph = *code - 0x20;
    }
    *left = gFontGlyphMargins[glyph][0];
    *right = gFontGlyphMargins[glyph][1];
}

void TextMeasure(u8 *p, s32 *x, u32 count) {
    u16 code;
    s32 left;
    s32 width;
    u32 i;
    u8 *s;

    if (count != 0) {
        s = p;
        for (i = 0; i < count; i++) {
            code = *s++;
            if (*s >= 0xF0) {
                code += *s++ << 8;
            }
            FontGlyphMargins(&code, &left, &width);
            gMsgWideFont = FontIsHalfWidth(code);
            if (*x != 0) {
                *x -= left;
            }
            if (gMsgWideFont == 0) {
                if ((u32)(left + width + 3) >= 0x18) {
                    *x += 0x18;
                } else {
                    *x += 3 + (left + width);
                }
            } else {
                if ((u32)(left + width + 3) >= 0xE) {
                    *x += 0xE;
                } else {
                    *x += 3 + (left + width);
                }
            }
        }
    }
}

/* blanks the cells of the box in the text map and in the side map */
void TextBoxClear(TextRect *r) {
    s32 w = r->width;
    s32 h = r->height;
    s32 i;
    s32 j;

    for (i = 0; i < h; i++) {
        for (j = 0; j < w; j++) {
            TextMapSet(r->x + j, r->y + i, TEXT_STRIDE, 6);
        }
    }
    r->width = TEXT_STRIDE;
    r->height = 0x80;
    r->x = 0;
    r->y = 0;
    gTextMapUseSide = 1;
    for (i = 0; i < h; i++) {
        for (j = 0; j < 0x20; j++) {
            TextMapSet(j, i, 0x20, 6);
        }
    }
    gTextMapUseSide = 0;
    TextUploadRect(r);
}

/* Copies a part of the text bitmap, its width rounded up to 32 where the bitmap
 * has room, to the texture; while the message window is open the second bitmap too. */
void TextUploadRect(TextRect *rect) {
    Transfer t;
    s32 rest = rect->width % 32;

    if (rest != 0) {
        s32 width = rect->width + (32 - rest);

        if (width > rect->stride) {
            t.width = rect->width;
        } else {
            t.width = width;
        }
    } else {
        t.width = rect->width;
    }
    t.height = rect->height;
    t.srcX = rect->x;
    t.dstX = rect->x;
    t.srcY = rect->y;
    t.dstY = rect->y;
    t.bufWidth = rect->stride;
    njSetTextureFn(rect->texture);
    if (gTextFlags & 2) {
        texLoadPart(rect->page, gTextLineBitmap, NJD_TEXATTR_TYPE_MEMORY, &t);
    } else {
        texLoadPart(rect->page, gTextWork, NJD_TEXATTR_TYPE_MEMORY, &t);
    }
    if (gMsgWindow.state != WIN_CLOSED && !(gTextFlags & 2)) {
        t.width = 32;
        t.height = 72;
        t.srcX = 0;
        t.srcY = 0;
        t.dstX = 0;
        t.dstY = 0;
        t.bufWidth = 32;
        if (EvtScnrFlagGet(0x8DF)) {
            texLoadPart(rect->page + 2, gTextSideBitmap, NJD_TEXATTR_TYPE_MEMORY, &t);
        } else {
            texLoadPart(rect->page + 6, gTextSideBitmap, NJD_TEXATTR_TYPE_MEMORY, &t);
        }
    }
}

/* Draws one line of `line->text` and returns the number of characters in it. */
s32 TextDrawLine(TextRender *line) { /* width in half-width characters */
    u8 count = 0;
    s32 row = 0;
    s32 column = 0;
    u8 *text = line->text;
    u16 code;

    TextFill(gTextWork, 0, line->width * 0x30);
    TextFill(gTextSideBitmap, 0, 0x600);
    do {

        if (text[1] >= 0xF0) {
            code = text[1];
            code = text[0] | (code << 8);
            text += 2;
        } else {
            code = *text++;
        }
        FontDrawGlyph(code, line->width, column * 0xC, row * 0x18);
        count++;
        gMsgWideFont = FontIsHalfWidth(code);
        if (!gMsgWideFont) {
            column += 2;
        } else {
            column++;
        }
        if (*text == 0x1F) {
            text++;
            column = 0;
            row++;
        }
        switch (*text) {
        case 0x1A:
            text++;
            gMsgWindow.flags |= WIN_PAGE_DONE;
            break;
        case 0x17:
            gMsgWindow.flags |= WIN_PAGE_DONE;
            if (text[1] == 0) {
                gMsgWindow.flags |= WIN_CLOSING;
            }
            break;
        case 0:
            gMsgWindow.flags |= WIN_PAGE_DONE | WIN_CLOSING;
            break;
        }
    } while (*text >= 0x20 && !(gMsgWindow.flags & WIN_PAGE_DONE));
    TextUploadRect((TextRect *)line);
    return count;
}

/* Draws one character at the window's cursor. */
void TextDrawAtCursor(TextRender *r) {
    r->width = 0x18;
    r->height = 0x18;
    r->x = gWin.x;
    r->y = gWin.line * 12;
    r->stride = 0x200;
    FontDrawGlyph(*(u16 *)r->text, 0x200, r->x, r->y);
    r->x = 0;
    r->y = 0;
    r->width = 0x1F8;
    r->height = 0x4A;
    TextUploadRect((TextRect *)r);
}

void TextDrawChar(TextRender *r) {
    r->width = 0x18;
    r->height = 0x18;
    FontDrawGlyph(*(u16 *)r->text, 0x200, r->x, r->y);
    r->x = 0;
    r->y = 0;
    r->width = 0x1F8;
    r->height = 0x4A;
    TextUploadRect((TextRect *)r);
}

/* Draws the next character or two at the message window's cursor and returns
 * where the text goes on. */
u8 *TextDrawBoxLine(TextRender *render) {
    u8 *p = render->text;
    s32 i;
    u16 code;
    s32 left;
    s32 right;

    render->width = 0x18;
    render->height = 0x18;
    render->stride = TEXT_STRIDE;
    for (i = 0; i < 2; i++) {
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
        render->x = gWin.x;
        render->y = gWin.line * 12;
        FontDrawGlyph(code, TEXT_STRIDE, render->x, render->y);
        gMsgWideFont = FontIsHalfWidth(code);
        if (gMsgWideFont == 0) {
            gWin.x = (u32)(left + right + 3) >= 26 ? gWin.x + 24 : gWin.x + 3 + (left + right);
        } else {
            gWin.x = (u32)(left + right + 3) >= 14 ? gWin.x + 14 : gWin.x + 3 + (left + right);
        }
        if (*p == 0x1F) {
            p++;
            gWin.x = 0;
            gWin.line += 2;
        }
        if (*p < 0x20) {
            break;
        }
    }
    render->width = 0x1F8;
    render->height = 0x4A;
    render->x = 0;
    render->y = 0;
    TextUploadRect((TextRect *)render);
    return p;
}

u8 *TextDrawPage(TextRender *box, s32 small) {
    u16 code;
    s32 left;
    s32 right;
    u8 *p;

    box->width = 0x1F8;
    box->height = 0x80;
    box->stride = TEXT_STRIDE;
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
        FontDrawGlyph(code, 0x200, gWin.x + box->x, gWin.line * 0xC);
        gMsgWideFont = FontIsHalfWidth(code);
        if (gMsgWideFont == 0) {
            gWin.x = (u32)(left + right + 3) >= 0x1A ? gWin.x + 0x18 : gWin.x + 3 + (left + right);
        } else {
            gWin.x = (u32)(left + right + 3) >= 0xE ? gWin.x + 0xE : gWin.x + 3 + (left + right);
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
    TextUploadRect((TextRect *)box);
    return p;
}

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
