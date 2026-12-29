#include "common.h"
#include "field_draw.h"

extern void ScriptVarWrite(u8 width, u16 offset, u32 value);
extern u8 *gSaveData;
extern u8 *gTextBufferBlock;
extern u8 *gTextTexInfo;
extern NJS_TEXANIM *gMsgTileCells;
extern u8 *gMenuBackgroundUv;
extern u8 *evtMsgTileGrid;
extern u8 *gMenuBackground;
extern void MenuTextReset(void);

void FieldPlaceToScriptVar(void) {
    ScriptVarWrite(2, 0x120, gSaveData[0x668] + 1);
}

/* the 16x16 cells of the menu's tile sheet, 16 to a row */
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
    evtMsgTileGrid = p;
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
