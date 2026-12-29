#include "common.h"

extern u8 *gTextWork; /* the text's working memory */
extern u8 *D_00236E7C;
extern u8 *D_00236E80;
extern u8 gMsgTextColor;
extern u8 *D_002467F0;

void TextFill(u8 *texture, s32 value, s32 size);

void TextInit(void) {
    D_00236E7C = gTextWork + 0x20000;
    D_00236E80 = D_00236E7C + 0x2000;
    D_002467F0 = D_00236E80 + 0x8000;
    TextFill(gTextWork, 0, 0x20000);
    TextFill(D_00236E7C, 0, 0x2000);
    TextFill(D_00236E80, 0, 0x8000);
    gMsgTextColor = 0xF;
}
