#include "common.h"

typedef struct {
    s32 kind;
    u8 pad4[0x38];
} Record;

extern Record *D_0023A390;
extern s32 D_0024683C;

void SaveRowTextDraw(s32 id, s32 slot);

void MenuCardRowsDraw(void) {
    Record *record;
    s32 slot;
    s32 i;

    record = D_0023A390;
    record += D_0024683C;
    for (i = D_0024683C, slot = 0; i < D_0024683C + 6; i++, record++, slot++) {
        switch (record->kind) {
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
