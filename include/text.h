/*
 * The text renderer linked into the field, title and ending programs: Shift-JIS
 * text drawn with a one-bit font into a 4444 bitmap, then copied to textures.
 */
#ifndef TEXT_H
#define TEXT_H

#include "common.h"
#include "field_text.h"

#define FONT_ROW_GLYPHS 0xD0 /* glyphs per lead byte in the font's numbering */

/* gTextFlags */
#define TEXT_SECOND_PAGE 2 /* draw into the second bitmap */

/* the two control bytes that end a line in a message */
#define TEXT_LINE_BREAK_0 0x0D
#define TEXT_LINE_BREAK_1 0x07

/* true for the first byte of a two-byte Shift-JIS character */
#define IS_SJIS_LEAD(c) (((c) >= 0x81 && (c) <= 0x9F) || ((c) >= 0xE0 && (c) <= 0xFC))

/* the rectangle njReLoadRectangleTexturePartNum takes */
typedef struct {
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 sourceX;
    s32 sourceY;
    s32 stride;
} TextUpload;

#endif
