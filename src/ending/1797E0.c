#include "common.h"

extern s32 gTextWork; /* the text's working memory */
extern s32 gTextTileMap;
extern s32 D_00182878;
extern s32 D_00183188;
extern u8 gTextColor;
extern u8 *EndingHeapAlloc(s32 size);
extern void TextFill(s32 texture, s32 value, s32 size);

/* the field's TextInit (src/field/19E888.c) */
static inline void TextLayOut(void) {
    gTextTileMap = gTextWork + 0x20000;
    D_00182878 = gTextTileMap + 0x2000;
    D_00183188 = D_00182878 + 0x8000;
    TextFill(gTextWork, 0, 0x20000);
    TextFill(gTextTileMap, 0, 0x2000);
    TextFill(D_00182878, 0, 0x8000);
    gTextColor = 0xF;
}

void TextInit(void) {
    gTextWork = (s32)EndingHeapAlloc(0x2A000);
    TextLayOut();
}
