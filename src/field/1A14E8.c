#include "common.h"

typedef struct {
    s16 pad0[8];
    u16 glyph; /* one more for each row */
    u16 pad12;
} Label;

typedef struct {
    u8 pad0[0xA0];
    Label row;
} Labels;

extern Labels gMenuColumnCell;
extern s32 gMenuCellColumnCount;

void MenuDrawTextCell(f32 x, f32 y, Label *label, s32 arg);

/* draws a column of cells, each with the next glyph */
void MenuDrawCellColumn(s32 x, s32 y) {
    Label label = gMenuColumnCell.row;
    s32 i;

    for (i = 0; i < gMenuCellColumnCount; i++) {
        MenuDrawTextCell(x, i * 0x18 + y, &label, 0);
        label.glyph++;
    }
}
