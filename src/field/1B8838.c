#include "common.h"
#include "field_draw.h"
#include "slots.h"

#define njTextureShading (((void (**)(s32))njTextureFilterModeSlot)[0])

extern u16 *evtMsgTileGrid;
extern NJS_TEXLIST gMsgTexList;
extern NJS_TEXANIM *gMsgTileCells;

/* draws the grid of background tiles, a run of equal tiles as one wide sprite */
void MsgTileGridDraw(void) {
    NJS_SPRITE sprite;
    u16 *tiles = evtMsgTileGrid;
    u8 x;
    u8 y;
    s32 n;
    s32 k;

    njTextureShading(0);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    sprite.tlist = &gMsgTexList;
    sprite.tanim = gMsgTileCells;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    sprite.ang = 0;
    for (y = 0; y < 30; y++) {
        for (x = 0; x < 40; x++, tiles++) {
            if (*tiles != 0) {
                for (n = 1, k = x + 1; k < 40 && tiles[n] == *tiles; n++, k++) {
                }
                sprite.p.x = x * 16 - 8;
                sprite.p.y = y * 16;
                sprite.sx = n;
                njDrawSprite2D(&sprite, *tiles, -1.21f, 0x20);
                x += n - 1;
                tiles += n - 1;
            }
        }
    }
}
