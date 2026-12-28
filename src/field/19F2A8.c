#include "common.h"

extern void TextUploadRect(void *);
extern void FontDrawGlyph(u16, s32, s32, s32);

void TextDrawChar(void *arg0) {
    *((s32 *) (((u8 *) arg0) + 8)) = 0x18;
    *((s32 *) (((u8 *) arg0) + 0xC)) = 0x18;
    FontDrawGlyph(*(*((u16 **) (((u8 *) arg0) + 0x1C))), 0x200, *((s32 *) (((u8 *) arg0) + 0x10)), *((s32 *) (((u8 *) arg0) + 0x14)));
    *((s32 *) (((u8 *) arg0) + 0x10)) = 0;
    *((s32 *) (((u8 *) arg0) + 0x14)) = 0;
    *((s32 *) (((u8 *) arg0) + 8)) = 0x1F8;
    *((s32 *) (((u8 *) arg0) + 0xC)) = 0x4A;
    TextUploadRect(arg0);
}
