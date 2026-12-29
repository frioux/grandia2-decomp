#include "common.h"

extern void CardDrawRow(s32 size, s32 b);

void CardDrawKindMessage(s32 kind) {
    switch (kind) {
    case 1:
        CardDrawRow(0x6000, 0);
        break;
    case 2:
        CardDrawRow(0x7000, 0);
        break;
    case 3:
        CardDrawRow(0x9000, 0);
        break;
    }
}

extern s32 gCardState;
extern void CardFileName(s32 i, void *out);
extern void CardDeleteFile(s32 a, void *b);

void CardDeleteSlot(s32 arg0, s32 arg1) {
    u8 unused[0x60];
    u8 buffer[0x20];

    CardFileName(arg1 & 0xFF, buffer);
    CardDeleteFile(arg0, buffer);
    gCardState = 4;
}
