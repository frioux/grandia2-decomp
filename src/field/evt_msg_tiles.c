/* The grid of tiles the frames of event messages are drawn from. */
#include "common.h"
#include "field_draw.h"
#include "slots.h"

extern u8 *gTextBufferBlock;
extern u8 *gTextTexInfo;
extern NJS_TEXANIM *gMsgTileCells;
extern u8 *gMenuBackgroundUv;
extern u16 *evtMsgTileGrid;
extern u8 *gMenuBackground;
extern void MenuTextReset(void);
extern u16 gMsgState;
extern s8 gEvtMsgTileKindTable[];
extern s8 evtMsgTilePieceTable[];
extern s8 evtMsgTileMergeTable[];
extern s8 evtMsgTileJunctionTable[];
extern NJS_TEXLIST gMsgTexList;

void EvtMsgTilePut(s32 x, s32 y, u16 kind);

/* carves the tile grid and its cells out of the text buffer: 16x16 cells of the
 * tile sheet, 16 to a row */
void MsgTileGridInit(void) {
    NJS_TEXANIM *cell;
    u8 *p;
    s32 row;
    s32 width = 16;
    s32 height = 16;
    s32 column;

    p = gTextBufferBlock + 0x34000;
    gMsgTileCells = (NJS_TEXANIM *) p;
    p += 0xA00;
    evtMsgTileGrid = (u16 *) p;
    p += 0x960;
    gTextTexInfo = p;
    p += 0x840;
    gMenuBackgroundUv = p;
    p += 0x20;
    gMenuBackground = p;
    cell = gMsgTileCells;
    for (row = 0; row < 8; row++) {
        for (column = 0; column < 16; column++) {
            cell->sx = width;
            cell->sy = height;
            cell->cx = 0;
            cell->cy = 0;
            cell->u1 = column * width + 1;
            cell->v1 = height * row + 1;
            cell->u2 = column * width + 15;
            cell->v2 = height * row + 15;
            cell->texid = 0;
            cell->attr = 0;
            cell++;
        }
    }
    MenuTextReset();
}

/* empties the 40 by 30 cells */
void EvtMsgTileGridClear(void) {
    u16 *tile = evtMsgTileGrid;
    s32 i;

    for (i = 0; i < 40 * 30; i++) {
        *tile++ = 0;
    }
}

/* draws a window frame with a title row: corners, edges and the fill tile */
void EvtMsgTileFramePlain(s32 left, s32 top, s32 right, s32 bottom) {
    s32 x;
    s32 y;
    s32 tile;

    for (y = top; y <= bottom; y++) {
        for (x = left; x <= right; x++) {
            if (x == left) {
                if (y == top) {
                    tile = 1;
                } else {
                    tile = 0xD;
                    if (y == bottom) {
                        tile = 0xB;
                    } else if (y == top + 1) {
                        tile = 0x1C;
                    }
                }
            } else if (x == right) {
                if (y == top) {
                    tile = 2;
                } else {
                    tile = 0xE;
                    if (y == bottom) {
                        tile = 0xC;
                    } else if (y == top + 1) {
                        tile = 0x1D;
                    }
                }
            } else {
                tile = y == top;
                if (tile) {
                    tile = 5;
                } else {
                    tile = y != bottom ? 0 : 0xF;
                }
            }
            if (tile == 0) {
                tile = 0x60;
            }
            evtMsgTileGrid[y * 40 + x] = tile;
        }
    }
}

/* empties a rectangle of cells */
void EvtMsgTileRectClear(s32 left, s32 top, s32 right, s32 bottom) {
    s32 x;
    s32 y;

    for (y = top; y <= bottom; y++) {
        s32 row = y * 40;

        for (x = left; x <= right; x++) {
            evtMsgTileGrid[row + x] = 0;
        }
    }
}

/* a window frame: corners 1, 2, 5, 6, edges 3, 4, 7 and fill 8 */
void EvtMsgTileFrame(s32 left, s32 top, s32 right, s32 bottom) {
    s32 x;
    s32 y;
    s32 kind;

    for (y = top; y <= bottom; y++) {
        for (x = left; x <= right; x++) {
            if (x == left) {
                if (y == top) {
                    kind = 1;
                } else {
                    kind = 5;
                    if (y == bottom) {
                        kind = 3;
                    }
                }
            } else if (x == right) {
                if (y == top) {
                    kind = 2;
                } else {
                    kind = 6;
                    if (y == bottom) {
                        kind = 4;
                    }
                }
            } else {
                kind = y == top;
                if (kind) {
                    kind = 7;
                } else {
                    kind = y != bottom ? 0 : 8;
                }
            }
            EvtMsgTilePut(x, y, kind);
        }
    }
}

/* a straight run of line tiles, downwards or to the right */
void EvtMsgTileLine(s32 x0, s32 y0, s32 x1, s32 y1) {
    s32 x;
    s32 y;

    if (x0 == x1) {
        for (y = y0; y <= y1; y++) {
            EvtMsgTilePut(x0, y, 0x11);
        }
    } else {
        for (x = x0; x <= x1; x++) {
            EvtMsgTilePut(x, y0, 0x12);
        }
    }
}

/* Writes one cell of the 40 wide tile map and reshapes it and its four
   neighbours to join up. */
void EvtMsgTilePut(s32 x, s32 y, u16 kind) {
    u16 oldKind, piece, up, down, left, right, joins;
    u16 menuMsg;
    s32 tileSet;

    tileSet = ((gMsgState & 0xF000) == 0xE000) ? 0x40 : 0;
    oldKind = evtMsgTileGrid[y * 40 + x];
    if (oldKind >= 0x21) oldKind = 0x21;
    oldKind = gEvtMsgTileKindTable[oldKind];
    if (oldKind == 0) {
        piece = kind;
    } else {
        up = evtMsgTileGrid[y * 40 + x - 40];
        down = evtMsgTileGrid[y * 40 + x + 40];
        left = evtMsgTileGrid[y * 40 + x - 1];
        right = evtMsgTileGrid[y * 40 + x + 1];
        piece = evtMsgTileMergeTable[oldKind + kind * 33];
        if (up >= 0x21) up = 0x21;
        if (down >= 0x21) down = 0x21;
        if (left >= 0x21) left = 0x21;
        if (right >= 0x21) right = 0x21;
        up = gEvtMsgTileKindTable[up];
        down = gEvtMsgTileKindTable[down];
        left = gEvtMsgTileKindTable[left];
        if (piece == 0xFFFF) piece = kind;
        if (oldKind == 0x21) piece = kind;
        right = gEvtMsgTileKindTable[right];
        if (piece == 0x13) {
            joins = up == 0x11;
            if (down == 0x11) joins |= 2;
            if (left == 0x12) joins |= 4;
            if (right == 0x12) joins |= 8;
            piece = evtMsgTileJunctionTable[joins];
        }
        if (piece == 0x12) {
            if (up == 0x11) piece = 0x10;
            if (piece == 0x12) {
                if (down == 0x11) piece = 0xF;
                if (piece == 0x12) {
                    if (left == 0x11) left = 0xE;
                    if (left == 0x17) left = 0x10;
                    if (left == 0x15) left = 0xF;
                    if (left == 0xD) left = 0x13;
                    if (right == 0x11) right = 0xD;
                    if (right == 0x16) right = 0x10;
                    if (right == 0x14) right = 0xF;
                    if (right == 0xE) right = 0x13;
                }
            }
        }
        if (piece == 0x11) {
            if (up == 0x12) up = 0xF;
            if (up == 0x17) up = 0xD;
            if (up == 0x16) up = 0xE;
            if (up == 0x10) up = 0x13;
            if (down == 0x12) down = 0x10;
            if (down == 0x15) down = 0xD;
            if (down == 0x14) down = 0xE;
            if (down == 0xF) down = 0x13;
            if (left == 0x12) piece = 0xE;
            if (piece == 0x11) {
                if (right == 0x12) piece = 0xD;
            }
        }
        if (piece == 0xB) {
            if (up == 0x21) piece = 0xF;
        }
        if (piece == 0xC) {
            if (down == 0x21) piece = 0x10;
        }
        if (piece == 9) {
            if (left == 0x21) piece = 0xE;
        }
        if (piece == 0xA) {
            if (right == 0x21) piece = 0xD;
        }
        up = evtMsgTilePieceTable[up];
        down = evtMsgTilePieceTable[down];
        left = evtMsgTilePieceTable[left];
        right = evtMsgTilePieceTable[right];
        if (up == 0x21) up = 0x60;
        if (down == 0x21) down = 0x60;
        if (left == 0x21) left = 0x60;
        if (right == 0x21) right = 0x60;
        evtMsgTileGrid[y * 40 + x - 40] = up;
        evtMsgTileGrid[y * 40 + x + 40] = down;
        evtMsgTileGrid[y * 40 + x - 1] = left;
        evtMsgTileGrid[y * 40 + x + 1] = right;
    }
    if (piece == 0x21) {
        piece = 0x60;
    } else if (piece == 0) {
        piece = 0x60;
    } else {
        piece = evtMsgTilePieceTable[piece];
    }
    menuMsg = gMsgState & 0xF000;
    if (menuMsg == 0xE000) {
        up = evtMsgTileGrid[y * 40 + x - 40];
        left = evtMsgTileGrid[y * 40 + x - 1];
        if ((gMsgState & 0xF000) == menuMsg && piece != 0 && piece != 0x60) {
            up -= 0x40;
            left -= 0x40;
        }
        if (piece == 7) {
            if (up == 1) piece = 0x11;
        } else if (piece == 8) {
            if (up == 2) piece = 0x13;
        } else if (piece == 5) {
            if (left == 1) piece = 0x10;
        } else if (piece == 6) {
            if (left == 3) piece = 0x14;
        } else if (piece == 2) {
            if (left == 5) evtMsgTileGrid[y * 40 + x - 1] = tileSet + 0x12;
        } else if (piece == 3) {
            if (up == 7) evtMsgTileGrid[y * 40 + x - 40] = tileSet + 0x15;
        } else if (piece == 4) {
            if (up == 8) evtMsgTileGrid[y * 40 + x - 40] = tileSet + 0x17;
            if (left == 6) evtMsgTileGrid[y * 40 + x - 1] = tileSet + 0x16;
        }
        if (piece != 0 && piece != 0x60) piece += tileSet;
    }
    evtMsgTileGrid[y * 40 + x] = piece;
}

/* draws the grid of background tiles, a run of equal tiles as one wide sprite */
void MsgTileGridDraw(void) {
    NJS_SPRITE sprite;
    u16 *tiles = evtMsgTileGrid;
    u8 x;
    u8 y;
    s32 n;
    s32 k;

    (*(void (**)(s32))njTextureFilterModeSlot)(0);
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
