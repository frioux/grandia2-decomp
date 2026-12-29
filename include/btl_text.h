/* Text in the battle: the font (src/battle/btl_font.c), measuring and clearing
 * (btl_text.c). */
#ifndef BTL_TEXT_H
#define BTL_TEXT_H

#include "common.h"
#include "btl_draw.h"

/* in the flags of TextRender and BtlTextClear; the low byte is the length */
#define TEXT_LEFT 0x100
#define TEXT_WIDE 0x200     /* the texture is 512 wide, not 256 */
#define TEXT_PLAIN 0x400    /* without a shadow */

/* the part of a texture that is loaded again */
typedef struct {
    s32 width;
    s32 height;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 stride;
} TextureRect;

/* The columns a narrow character uses of its 24. */
typedef struct {
    u8 left;
    u8 width;
} GlyphSpan;

extern u8 *btlFontData;
extern GlyphSpan *btlFontSpans;

extern void TextFontLoad(void);
extern s32 TextGlyphDecode(u16 code, u8 *out);
extern void TextRender(u8 *text, void *texture, s32 flags);
extern void BtlTextClear(s32 texture, s32 flags);
extern s32 TextWidth(u8 *text, s32 length);
extern s32 TextLineFit(u8 *text, s32 length, s32 limit);
extern void UtilFillWords(void *out, s32 count, s32 word);

#endif
