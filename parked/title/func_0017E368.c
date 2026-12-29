/* Parked: score 170. */
#include "common.h"

#pragma nosched
extern u8 *titleTextWork;
extern s32 *gTextTileMap;
extern u8 *D_0018BA94;
extern u8 *D_0018EFA4;
extern u8 gTextColor;
extern void *TitleHeapAlloc(s32 size);
extern void TextFill(void *p, s32 c, s32 size);

void TextInit(void) {
    u8 *block = TitleHeapAlloc(0x2A000);
    s32 temp_new;
    gTextTileMap = block + 0x20000;
    D_0018BA94 = gTextTileMap + 0x2000;
    temp_new = D_0018BA94 + 0x8000;
    D_0018EFA4 = temp_new;
    titleTextWork = block;
    do {
    }
    while (0);
    TextFill(block, 0, 0x20000);
    TextFill(gTextTileMap, 0, 0x2000);
    TextFill(D_0018BA94, 0, 0x8000);
    gTextColor = 0xF;
}
