/* Parked: score 120. Order of the store of the block's address. */
#include "common.h"

extern u8 *gTextWork;
extern u8 *gTextTileMap;
extern u8 *D_00182878;
extern u8 *D_00183188;
extern u8 gTextColor;

u8 *EndingHeapAlloc(s32);
void TextFill(void *, u16, s32);

void TextInit(void) {
    u8 *base = EndingHeapAlloc(0x2A000);
    u8 *a = base + 0x20000;
    u8 *b = a + 0x2000;
    u8 *c = b + 0x8000;

    gTextTileMap = a;
    D_00182878 = b;
    D_00183188 = c;
    gTextWork = base;
    TextFill(gTextWork, 0, 0x20000);
    TextFill(gTextTileMap, 0, 0x2000);
    TextFill(D_00182878, 0, 0x8000);
    gTextColor = 0xF;
}
