#include "common.h"

extern s32 titleTextWork; /* the text's working memory */
extern s32 gTextTileMap;
extern s32 D_0018BA94;
extern s32 D_0018EFA4;
extern u8 gTextColor;
extern u8 *TitleHeapAlloc(s32 size);
extern void TextFill(s32 texture, s32 value, s32 size);

/* the field's TextInit (src/field/19E888.c) */
static inline void TextLayOut(void) {
    gTextTileMap = titleTextWork + 0x20000;
    D_0018BA94 = gTextTileMap + 0x2000;
    D_0018EFA4 = D_0018BA94 + 0x8000;
    TextFill(titleTextWork, 0, 0x20000);
    TextFill(gTextTileMap, 0, 0x2000);
    TextFill(D_0018BA94, 0, 0x8000);
    gTextColor = 0xF;
}

void TextInit(void) {
    titleTextWork = (s32)TitleHeapAlloc(0x2A000);
    TextLayOut();
}
