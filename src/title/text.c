/*
 * The text renderer (the same module as the field's and the ending's): Shift-JIS
 * strings drawn with a one-bit font into 4444 bitmaps, then copied to textures.
 */
#include "common.h"
#include "slots.h"
#include "text.h"

extern u16 *titleTextWork; /* the bitmap, the start of the working memory */
extern u16 *gTextTileMap;  /* its side bitmap */
extern u16 *gTextSecondPage;    /* the second page */
extern u16 *gTextWorkEnd;    /* end of the working memory */
extern s32 gTextMapSelect; /* 1: TextMapSet and FontDrawGlyph use the side bitmap */
extern u8 gTextColor;      /* low nibble: ink, high nibble: paper */
extern u8 gTextHalfWidth;  /* the last character drawn was half width */
extern u16 gFontGlyphColor;     /* ink pixel */
extern u16 gTextBlitColor;     /* paper pixel */
extern u8 gTextEdgeStyle;      /* shadow: 0 drop shadow, 1 outline */
extern u16 gTextFlags;     /* TEXT_SECOND_PAGE */
extern u8 *gFontGlyphs;    /* one bit per pixel */
extern u16 *gFontCodeTable; /* character codes by glyph number */
extern u8 (*gFontMargins)[2]; /* blank columns left and right of each glyph */
extern s32 gFontCodeCount;

extern u8 *TitleHeapAlloc(s32 size);
extern void TitleHeapFree(void *block);

void TextFill(void *dst, u16 value, s32 size);
u8 FontIsHalfWidth(u16 code);
void FontCodeFromSjis(u16 *out, u16 *sjis);
void FontGlyphMargins(u16 *code, s32 *left, s32 *right);
void FontDrawGlyph(u16 code, s32 stride, s32 x, s32 y);
void TextUploadRect(TextRect *rect);
void TextMapSet(s32 x, s32 y, s32 stride, u16 color);

/* divides the working memory into its bitmaps and clears them */
static inline void TextLayOut(void) {
    gTextTileMap = titleTextWork + 0x10000;
    gTextSecondPage = gTextTileMap + 0x1000;
    gTextWorkEnd = gTextSecondPage + 0x4000;
    TextFill(titleTextWork, 0, 0x20000);
    TextFill(gTextTileMap, 0, 0x2000);
    TextFill(gTextSecondPage, 0, 0x8000);
    gTextColor = 0xF;
}

void TextInit(void) {
    titleTextWork = (u16 *)TitleHeapAlloc(0x2A000);
    TextLayOut();
}

/* `withFont`: free the font's tables too */
void TextFree(s32 withFont) {
    if (withFont != 0) {
        TitleHeapFree(gFontGlyphs);
        TitleHeapFree(gFontCodeTable);
        TitleHeapFree(gFontMargins);
    }
    TitleHeapFree(titleTextWork);
}

/* The character code of the glyph number `code`; returns which font it is in. */
s32 FontSjisFromCode(u16 *out, u16 *code) {
    u16 glyph;
    s32 font;

    if (*code >= 0x100) {
        u16 wide = FONT_ROW_GLYPHS;

        glyph = (((*code & 0xF00) >> 8) + 1) * wide;
        font = (u16)(glyph + 0xFFE0);
        glyph = (*code & 0xFF) + font;
    } else {
        glyph = *code - 0x20;
    }
    *out = gFontCodeTable[glyph];
    if (*out <= 0x889E) {
        font = 2;
    } else {
        font = (*out <= 0x989E) ? 3 : 4;
    }
    return font;
}

/* the font's code for a Shift-JIS character */
void FontCodeFromSjis(u16 *out, u16 *sjis) {
    s32 i;

    *out = 0xF030;
    for (i = 0; i < gFontCodeCount && gFontCodeTable[i] != 0; i++) {
        if (*sjis == gFontCodeTable[i]) {
            if (i < FONT_ROW_GLYPHS) {
                *out = i + 0x20;
            } else {
                *out = (((i - FONT_ROW_GLYPHS) / FONT_ROW_GLYPHS + 0xF0) << 8) | (i % FONT_ROW_GLYPHS + 0x20);
            }
            return;
        }
    }
}

u8 FontIsHalfWidth(u16 code) {
    return code < 0x100;
}

void FontGlyphMargins(u16 *code, s32 *left, s32 *right) {
    s32 glyph;
    s32 base;

    if (*code >= 0x100) {
        u16 wide = FONT_ROW_GLYPHS;

        glyph = (((*code & 0xF00) >> 8) + 1) * wide;
        base = 0x20;
        base = glyph - base;
        glyph = base + (*code & 0xFF);
    } else {
        glyph = *code - 0x20;
    }
    *left = gFontMargins[glyph][0];
    *right = gFontMargins[glyph][1];
}

/* adds the width of `count` characters of a string to *x */
void TextMeasure(u8 *text, s32 *x, u32 count) {
    u16 code;
    s32 left;
    s32 right;
    u32 i;
    u8 *s;

    if (count != 0) {
        s = text;
        for (i = 0; i < count; i++) {
            code = *s++;
            if (*s >= 0xF0) {
                code += *s++ << 8;
            }
            FontGlyphMargins(&code, &left, &right);
            gTextHalfWidth = FontIsHalfWidth(code);
            if (*x != 0) {
                *x -= left;
            }
            if (gTextHalfWidth == 0) {
                if ((u32)(left + right + 3) >= 0x18) {
                    *x += 0x18;
                } else {
                    *x += 3 + (left + right);
                }
            } else {
                if ((u32)(left + right + 3) >= 0xE) {
                    *x += 0xE;
                } else {
                    *x += 3 + (left + right);
                }
            }
        }
    }
}

/* clears a box of the bitmap and its texture */
void TextBoxClear(TextRect *rect) {
    s32 width = rect->width;
    s32 height = rect->height;
    s32 i;
    s32 j;

    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            TextMapSet(rect->x + j, rect->y + i, TEXT_STRIDE, 6);
        }
    }
    rect->width = TEXT_STRIDE;
    rect->height = 0x80;
    rect->x = 0;
    rect->y = 0;
    gTextMapSelect = 1;
    for (i = 0; i < height; i++) {
        for (j = 0; j < 0x20; j++) {
            TextMapSet(j, i, 0x20, 6);
        }
    }
    gTextMapSelect = 0;
    TextUploadRect(rect);
}

/* copies a box of the bitmap to its texture, the width rounded up to 32 */
void TextUploadRect(TextRect *rect) {
    TextUpload upload;
    s32 width = rect->width;
    s32 remainder = width % 32;

    if (remainder != 0) {
        s32 rounded = width + (32 - remainder);

        if (rect->stride < rounded) {
            upload.width = width;
        } else {
            upload.width = rounded;
        }
    } else {
        upload.width = width;
    }
    upload.height = rect->height;
    upload.sourceX = upload.x = rect->x;
    upload.sourceY = upload.y = rect->y;
    upload.stride = rect->stride;
    ((s32 (*)(void *))*(s32 *)njSetTextureSlot)(rect->texture);
    if (gTextFlags & TEXT_SECOND_PAGE) {
        (*(s32 (**)(s32, u16 *, s32, TextUpload *))njReLoadRectangleTexturePartNumSlot)(rect->page, gTextSecondPage, 0x40000000, &upload);
    } else {
        (*(s32 (**)(s32, u16 *, s32, TextUpload *))njReLoadRectangleTexturePartNumSlot)(rect->page, titleTextWork, 0x40000000, &upload);
    }
}

/* draws a line of fixed-width Shift-JIS text and uploads it */
void TextDrawSjis(u8 *text, s32 x, s32 y, s32 width) {
    s32 column = 0;

    if (text != NULL) {
        u16 glyph;
        u16 code;
        TextRect rect;

        TextFill(titleTextWork, 0, 0x20000);
        TextFill(gTextTileMap, 0, 0x2000);
        while (*text != 0) {
            if (IS_SJIS_LEAD(*text)) {
                code = *text++ << 8;
                code += *text++;
            } else {
                code = *text++ << 8;
                code += 0x20;
            }
            FontCodeFromSjis(&glyph, &code);
            FontDrawGlyph(glyph, width, column * 12, 0);
            gTextHalfWidth = FontIsHalfWidth(glyph);
            if (gTextHalfWidth == 0) {
                column += 2;
            } else {
                column += 1;
            }
        }
        rect.texture = (void *)x;
        rect.page = y;
        rect.height = 0x18;
        rect.width = width;
        rect.stride = width;
        rect.x = 0;
        rect.y = 0;
        TextUploadRect(&rect);
    }
}

/* as TextDrawSjis, each character as wide as its glyph */
void TextDrawSjisProportional(u8 *text, s32 texture, s32 page, s32 width) {
    TextRect rect;
    u16 glyph;
    u16 code;
    s32 left;
    s32 right;
    s32 x = 0;

    if (text != NULL) {
        TextFill(titleTextWork, 0, 0x20000);
        TextFill(gTextTileMap, 0, 0x2000);
        while (*text != 0) {
            if (IS_SJIS_LEAD(*text)) {
                code = *text++ << 8;
                code += *text++;
            } else {
                code = *text++ << 8;
                code += 0x20;
            }
            FontCodeFromSjis(&glyph, &code);
            FontGlyphMargins(&glyph, &left, &right);
            if (x != 0) {
                x -= left;
            }
            FontDrawGlyph(glyph, width, x, 0);
            gTextHalfWidth = FontIsHalfWidth(glyph);
            if (gTextHalfWidth == 0) {
                if ((u32)(left + right + 3) >= 0x1A) {
                    x += 0x18;
                } else {
                    x += 3 + (left + right);
                }
            } else {
                if ((u32)(left + right + 3) >= 0xE) {
                    x += 0xE;
                } else {
                    x += 3 + (left + right);
                }
            }
        }
        rect.texture = (void *)texture;
        rect.page = page;
        rect.height = 0x18;
        rect.width = width;
        rect.stride = width;
        rect.x = 0;
        rect.y = 0;
        TextUploadRect(&rect);
    }
}

/* draws n columns of a text into its page: two for a full character, one for a half */
void TextRenderString(TextRender *render, s32 n) {
    s32 line = 0;
    s32 column = 0;
    u8 *p = render->text;
    u16 code;
    u8 hi;

    if (gTextFlags & TEXT_SECOND_PAGE) {
        TextFill(gTextSecondPage, 0, render->stride * 0x30);
    } else {
        TextFill(titleTextWork, 0, render->stride * 0x30);
    }
    if (p == NULL) {
        TextUploadRect((TextRect *)render);
        return;
    }
    while (p[0] == 0x20 && p[1] < 0xF0) {
        p++;
        if (--n <= 0) {
            break;
        }
    }
    if (n > 0) {
        do {
            hi = p[1];
            if (hi >= 0xF0) {
                code = p[1];
                hi = p[0];
                code = hi | (code << 8);
                p++;
                p++;
            } else if (p[0] >= 0x20) {
                hi = *p;
                code = hi;
                p++;
            } else {
                break;
            }
            if (gTextFlags & TEXT_SECOND_PAGE) {
                s32 stride = render->stride;

                FontDrawGlyph(code, stride, column * 12 + render->x, 0);
            } else {
                s32 stride = render->stride;

                FontDrawGlyph(code, stride, (column + line) * 12, 0);
            }
            gTextHalfWidth = FontIsHalfWidth(code);
            if (!gTextHalfWidth) {
                column += 2;
            } else {
                column++;
            }
            if (p[0] == TEXT_LINE_BREAK_0 && p[1] == TEXT_LINE_BREAK_1) {
                p += 2;
                line++;
            }
        } while (column < n);
    }
    if (gTextFlags & TEXT_SECOND_PAGE) {
        render->x = 0;
    }
    TextUploadRect((TextRect *)render);
}

/* A glyph is followed by three pixels of space. */
static inline s32 gap(s32 v) {
    return v + 3;
}

/* as TextRenderString, proportionally spaced */
void TextRenderSjisString(TextRender *render, s32 n) {
    u16 code;
    s32 right;
    s32 line = 0;
    s32 left;
    s32 x = 0;
    s32 column = 0;
    u8 *p = render->text;

    if (gTextFlags & TEXT_SECOND_PAGE) {
        TextFill(gTextSecondPage, 0, render->stride * 0x30);
    } else {
        TextFill(titleTextWork, 0, render->stride * 0x30);
    }
    if (p == NULL) {
        TextUploadRect((TextRect *)render);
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
            FontGlyphMargins(&code, &left, &right);
            if (x != 0) {
                x -= left;
            }
            if (gTextFlags & TEXT_SECOND_PAGE) {
                FontDrawGlyph(code, render->stride, (x * 12) + render->x, 0);
            } else {
                FontDrawGlyph(code, render->stride, x + (line * 12), 0);
            }
            gTextHalfWidth = FontIsHalfWidth(code);
            if (!gTextHalfWidth) {
                column += 2;
                if ((u32)gap(left + right) >= 0x1A) {
                    x += 0x18;
                } else {
                    x = gap(x) + (left + right);
                }
            } else {
                column++;
                if ((u32)gap(left + right) >= 0xE) {
                    x += 0xE;
                } else {
                    x = gap(x) + (left + right);
                }
            }
            if ((p[0] == TEXT_LINE_BREAK_0) && (p[1] == TEXT_LINE_BREAK_1)) {
                p += 2;
                line++;
            }
        } while (column < n);
    }
    if (gTextFlags & TEXT_SECOND_PAGE) {
        render->x = 0;
    }
    TextUploadRect((TextRect *)render);
}

/* memset; both arms are the same */
void TextFill(void *dst, u16 value, s32 size) {
    if (size != size / 32 * 32) {
        memset(dst, value, size);
    } else {
        memset(dst, value, size);
    }
}

/* stack space the drawing reserves; nothing reads it */
typedef struct {
    s32 stride;
    s32 unused[7];
} GlyphTarget;

/* draws a character of the one-bit font into the 4444 page, with its shadow or outline */
void FontDrawGlyph(u16 code, s32 stride, s32 x, s32 y) {
    GlyphTarget target; /* nothing reads it */
    s32 size;
    s32 cols;
    u8 *glyph;
    u16 *base;
    u16 *limit;
    u16 *dst;
    u16 *under;
    u16 *shade;
    s32 col;
    s32 n;
    s32 i;
    s32 more;
    u8 bits;

    gTextMapSelect = 0;
    if (code == 0x20) {
        cols = 0xC;
        size = 0x120;
    } else {
        cols = 0x18;
        size = 0x240;
    }
    gFontGlyphColor = 0;
    switch (gTextColor & 0xF) {
    case 0:
        gFontGlyphColor = 6;
        break;
    case 1:
        gFontGlyphColor = 0xF00A;
        break;
    case 2:
        gFontGlyphColor = 0xF000;
        break;
    case 3:
        gFontGlyphColor = 0x800A;
        break;
    case 10:
        gFontGlyphColor = 0xFCC0;
        break;
    case 11:
        gFontGlyphColor = 0xFB55;
        break;
    case 12:
        gFontGlyphColor = 0xF4AC;
        break;
    case 13:
        gFontGlyphColor = 0xF8CA;
        break;
    case 14:
        gFontGlyphColor = 0xF666;
        break;
    case 4:
        gFontGlyphColor = 0xFCCC;
        break;
    case 5:
        gFontGlyphColor = 0xFCCC;
        break;
    case 6:
        gFontGlyphColor = 0xFCCC;
        break;
    case 7:
        gFontGlyphColor = 0xFCCC;
        break;
    case 8:
        gFontGlyphColor = 0xFCCC;
        break;
    case 9:
        gFontGlyphColor = 0xFCCC;
        break;
    case 15:
        gFontGlyphColor = 0xFCCC;
        break;
    }
    gTextBlitColor = 0;
    switch (gTextColor & 0xF0) {
    case 0:
        gTextBlitColor = 6;
        break;
    case 0x10:
        gTextBlitColor = 0xF00A;
        break;
    case 0x20:
        gTextBlitColor = 0xF000;
        break;
    case 0x30:
        gTextBlitColor = 0x800A;
        break;
    case 0xA0:
        gTextBlitColor = 0xFCC0;
        break;
    case 0xB0:
        gTextBlitColor = 0xFB55;
        break;
    case 0xC0:
        gTextBlitColor = 0xF4AC;
        break;
    case 0xD0:
        gTextBlitColor = 0xF8CA;
        break;
    case 0xE0:
        gTextBlitColor = 0xF666;
        break;
    case 0x40:
        gTextBlitColor = 0xFCCC;
        break;
    case 0x50:
        gTextBlitColor = 0xFCCC;
        break;
    case 0x60:
        gTextBlitColor = 0xFCCC;
        break;
    case 0x70:
        gTextBlitColor = 0xFCCC;
        break;
    case 0x80:
        gTextBlitColor = 0xFCCC;
        break;
    case 0x90:
        gTextBlitColor = 0xFCCC;
        break;
    case 0xF0:
        gTextBlitColor = 0xFCCC;
        break;
    }
    if (code >= 0x100) {
        u16 wide = FONT_ROW_GLYPHS;
        glyph = gFontGlyphs + ((code & 0xFF) - 0x20) * (size >> 3);
        glyph += (((code & 0xF00) >> 8) + 1) * ((size >> 3) * wide);
    } else {
        glyph = gFontGlyphs + (code - 0x20) * (size >> 3);
    }
    col = 0;
    n = 0;
    target.stride = stride;
    y *= stride;

    if (gTextFlags & TEXT_SECOND_PAGE) {
        dst = gTextSecondPage + y + x;
        base = gTextSecondPage;
        limit = gTextWorkEnd;
    } else if (gTextMapSelect == 1) {
        dst = gTextTileMap + y + x;
        base = gTextTileMap;
        limit = gTextSecondPage;
    } else {
        dst = titleTextWork + y + x;
        base = titleTextWork;
        limit = gTextTileMap;
    }
    switch (gTextEdgeStyle) {
    case 0:
        shade = dst + stride + 1;
        under = dst;
        break;
    case 1:
        shade = dst + 2;
        under = dst + stride * 2;
        break;
    default:
        under = dst;
        shade = under;
        break;
    }
    while (n < size) {
        bits = *glyph++;
        for (i = 0; i < 8; i++) {
            if (bits & 0x80) {
                if (dst >= base && dst < limit) {
                    *dst = gFontGlyphColor;
                }
                switch (gTextEdgeStyle) {
                case 1:
                    if (under >= titleTextWork && under < gTextWorkEnd) {
                        *under = 0xF000;
                        if (*(dst - 1) != gFontGlyphColor) {
                            *(dst - 1) = 0xF000;
                        }
                        if (*(dst + 1) != gFontGlyphColor) {
                            *(dst + 1) = 0xF000;
                        }
                        if (*(dst - stride) != gFontGlyphColor) {
                            *(dst - stride) = 0xF000;
                        }
                        if (*(dst + stride) != gFontGlyphColor) {
                            *(dst + stride) = 0xF000;
                        }
                    }
                    /* fall through */
                case 0:
                    if (shade >= titleTextWork && shade < gTextWorkEnd) {
                        *shade = 0xF000;
                    }
                    break;
                }
            } else {
                if (dst >= base && dst < limit) {
                    if (code == 0x20) {
                        *dst = gTextBlitColor;
                    } else if (*dst == 0) {
                        *dst = gTextBlitColor;
                    }
                }
            }
            bits <<= 1;
            n++;
            more = n < size;
            if (more == 0) {
                break;
            }
            col++;
            dst++;
            shade++;
            under++;
            if (col >= cols) {
                dst -= cols;
                shade -= cols;
                under -= cols;
                col = 0;
                dst += stride;
                shade += stride;
                under += stride;
            }
        }
    }
}

/* a second copy of FontDrawGlyph */
void FontDrawGlyphSecond(u16 code, s32 stride, s32 x, s32 y) {
    GlyphTarget target; /* nothing reads it */
    s32 size;
    s32 cols;
    u8 *glyph;
    u16 *base;
    u16 *limit;
    u16 *dst;
    u16 *under;
    u16 *shade;
    s32 col;
    s32 n;
    s32 i;
    s32 more;
    u8 bits;

    gTextMapSelect = 0;
    if (code == 0x20) {
        cols = 0xC;
        size = 0x120;
    } else {
        cols = 0x18;
        size = 0x240;
    }
    gFontGlyphColor = 0;
    switch (gTextColor & 0xF) {
    case 0:
        gFontGlyphColor = 6;
        break;
    case 1:
        gFontGlyphColor = 0xF00A;
        break;
    case 2:
        gFontGlyphColor = 0xF000;
        break;
    case 3:
        gFontGlyphColor = 0x800A;
        break;
    case 10:
        gFontGlyphColor = 0xFCC0;
        break;
    case 11:
        gFontGlyphColor = 0xFB55;
        break;
    case 12:
        gFontGlyphColor = 0xF4AC;
        break;
    case 13:
        gFontGlyphColor = 0xF8CA;
        break;
    case 14:
        gFontGlyphColor = 0xF666;
        break;
    case 4:
        gFontGlyphColor = 0xFCCC;
        break;
    case 5:
        gFontGlyphColor = 0xFCCC;
        break;
    case 6:
        gFontGlyphColor = 0xFCCC;
        break;
    case 7:
        gFontGlyphColor = 0xFCCC;
        break;
    case 8:
        gFontGlyphColor = 0xFCCC;
        break;
    case 9:
        gFontGlyphColor = 0xFCCC;
        break;
    case 15:
        gFontGlyphColor = 0xFCCC;
        break;
    }
    gTextBlitColor = 0;
    switch (gTextColor & 0xF0) {
    case 0:
        gTextBlitColor = 6;
        break;
    case 0x10:
        gTextBlitColor = 0xF00A;
        break;
    case 0x20:
        gTextBlitColor = 0xF000;
        break;
    case 0x30:
        gTextBlitColor = 0x800A;
        break;
    case 0xA0:
        gTextBlitColor = 0xFCC0;
        break;
    case 0xB0:
        gTextBlitColor = 0xFB55;
        break;
    case 0xC0:
        gTextBlitColor = 0xF4AC;
        break;
    case 0xD0:
        gTextBlitColor = 0xF8CA;
        break;
    case 0xE0:
        gTextBlitColor = 0xF666;
        break;
    case 0x40:
        gTextBlitColor = 0xFCCC;
        break;
    case 0x50:
        gTextBlitColor = 0xFCCC;
        break;
    case 0x60:
        gTextBlitColor = 0xFCCC;
        break;
    case 0x70:
        gTextBlitColor = 0xFCCC;
        break;
    case 0x80:
        gTextBlitColor = 0xFCCC;
        break;
    case 0x90:
        gTextBlitColor = 0xFCCC;
        break;
    case 0xF0:
        gTextBlitColor = 0xFCCC;
        break;
    }
    if (code >= 0x100) {
        u16 wide = FONT_ROW_GLYPHS;
        glyph = gFontGlyphs + ((code & 0xFF) - 0x20) * (size >> 3);
        glyph += (((code & 0xF00) >> 8) + 1) * ((size >> 3) * wide);
    } else {
        glyph = gFontGlyphs + (code - 0x20) * (size >> 3);
    }
    col = 0;
    n = 0;
    target.stride = stride;
    y *= stride;

    if (gTextFlags & TEXT_SECOND_PAGE) {
        dst = gTextSecondPage + y + x;
        base = gTextSecondPage;
        limit = gTextWorkEnd;
    } else if (gTextMapSelect == 1) {
        dst = gTextTileMap + y + x;
        base = gTextTileMap;
        limit = gTextSecondPage;
    } else {
        dst = titleTextWork + y + x;
        base = titleTextWork;
        limit = gTextTileMap;
    }
    switch (gTextEdgeStyle) {
    case 0:
        shade = dst + stride + 1;
        under = dst;
        break;
    case 1:
        shade = dst + 2;
        under = dst + stride * 2;
        break;
    default:
        under = dst;
        shade = under;
        break;
    }
    while (n < size) {
        bits = *glyph++;
        for (i = 0; i < 8; i++) {
            if (bits & 0x80) {
                if (dst >= base && dst < limit) {
                    *dst = gFontGlyphColor;
                }
                switch (gTextEdgeStyle) {
                case 1:
                    if (under >= titleTextWork && under < gTextWorkEnd) {
                        *under = 0xF000;
                        if (*(dst - 1) != gFontGlyphColor) {
                            *(dst - 1) = 0xF000;
                        }
                        if (*(dst + 1) != gFontGlyphColor) {
                            *(dst + 1) = 0xF000;
                        }
                        if (*(dst - stride) != gFontGlyphColor) {
                            *(dst - stride) = 0xF000;
                        }
                        if (*(dst + stride) != gFontGlyphColor) {
                            *(dst + stride) = 0xF000;
                        }
                    }
                    /* fall through */
                case 0:
                    if (shade >= titleTextWork && shade < gTextWorkEnd) {
                        *shade = 0xF000;
                    }
                    break;
                }
            } else {
                if (dst >= base && dst < limit) {
                    if (code == 0x20) {
                        *dst = gTextBlitColor;
                    } else if (*dst == 0) {
                        *dst = gTextBlitColor;
                    }
                }
            }
            bits <<= 1;
            n++;
            more = n < size;
            if (more == 0) {
                break;
            }
            col++;
            dst++;
            shade++;
            under++;
            if (col >= cols) {
                dst -= cols;
                shade -= cols;
                under -= cols;
                col = 0;
                dst += stride;
                shade += stride;
                under += stride;
            }
        }
    }
}

/* sets one pixel of the bitmap, or of its side bitmap */
void TextMapSet(s32 x, s32 y, s32 stride, u16 color) {
    u16 *bitmap = titleTextWork;
    u16 *pixel;

    if (gTextMapSelect == 1) {
        bitmap = gTextTileMap;
    }
    pixel = (u16 *)((((u8 *)bitmap) + ((y * stride) * 2)) + (x * 2));
    *pixel = color;
}
