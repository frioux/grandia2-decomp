#include "common.h"
#include "field_text.h"

extern void TextUploadRect(void *);
extern void FontDrawGlyph(u16, s32, s32, s32);

void TextDrawChar(TextRender *r) {
    r->width = 0x18;
    r->height = 0x18;
    FontDrawGlyph(*(u16 *)r->text, 0x200, r->x, r->y);
    r->x = 0;
    r->y = 0;
    r->width = 0x1F8;
    r->height = 0x4A;
    TextUploadRect(r);
}
