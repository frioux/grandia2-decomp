#include "common.h"
#include "field_card.h"


void SaveRowTextDraw(s32 id, s32 slot);

/* draws the six rows of the save list that are on screen */
void MenuCardRowsDraw(void) {
    CardSummary *entry;
    s32 slot;
    s32 i;

    entry = gMenuSaveList;
    entry += gMenuCardTopRow;
    for (i = gMenuCardTopRow, slot = 0; i < gMenuCardTopRow + CARD_PAGE_ROWS; i++, entry++, slot++) {
        switch ((s32)entry->state) {
        case 0:
            SaveRowTextDraw(i, slot);
            break;
        case -0xFB:
            SaveRowTextDraw(i + 0x3000, slot);
            break;
        case -0xBF:
            SaveRowTextDraw(i + 0x5000, slot);
            break;
        case -0xF9:
        case -0xF5:
            SaveRowTextDraw(i + 0x4000, slot);
            break;
        default:
            SaveRowTextDraw(i + 0x5000, slot);
            break;
        }
    }
}
