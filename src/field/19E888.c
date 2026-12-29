#include "common.h"

extern u8 *gTextWork; /* the text's working memory */
extern u8 *gTextSideBitmap;
extern u8 *gTextLineBitmap;
extern u8 gMsgTextColor;
extern u8 *gTextLineBitmapEnd;

void TextFill(u8 *texture, s32 value, s32 size);

void TextInit(void) {
    gTextSideBitmap = gTextWork + 0x20000;
    gTextLineBitmap = gTextSideBitmap + 0x2000;
    gTextLineBitmapEnd = gTextLineBitmap + 0x8000;
    TextFill(gTextWork, 0, 0x20000);
    TextFill(gTextSideBitmap, 0, 0x2000);
    TextFill(gTextLineBitmap, 0, 0x8000);
    gMsgTextColor = 0xF;
}
