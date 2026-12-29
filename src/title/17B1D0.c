#include "common.h"

typedef struct {
    s16 unk0[8];
    u16 glyph; /* one more for each row */
    u16 unk12;
} Label;

typedef struct {
    u8 pad0[0xA0];
    Label row;
} Labels;

extern Labels D_0018BF60;
extern s32 gCardMessageRows;

void MenuDrawTextCell(f32 x, f32 y, Label *label, s32 arg);

void CardDrawCellColumn(s32 x, s32 y) {
    Label label = D_0018BF60.row;
    s32 i;

    for (i = 0; i < gCardMessageRows; i++) {
        MenuDrawTextCell(x, i * 0x18 + y, &label, 0);
        label.glyph++;
    }
}
