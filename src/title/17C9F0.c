#include "common.h"

typedef struct {
    s32 kind;
    u8 pad4[0x38];
} Record;

extern Record *gCardFileList;
extern s32 gCardListTop;

void CardDrawRow(s32 id, s32 slot);

void CardRowsDraw(void) {
    Record *record;
    s32 slot;
    s32 i;

    record = gCardFileList;
    record += gCardListTop;
    for (i = gCardListTop, slot = 0; i < gCardListTop + 6; i++, record++, slot++) {
        switch (record->kind) {
        case 0:
            CardDrawRow(i, slot);
            break;
        case -0xFB:
            CardDrawRow(i + 0x3000, slot);
            break;
        case -0xBF:
            CardDrawRow(i + 0x5000, slot);
            break;
        case -0xF9:
        case -0xF5:
            CardDrawRow(i + 0x4000, slot);
            break;
        default:
            CardDrawRow(i + 0x5000, slot);
            break;
        }
    }
}
