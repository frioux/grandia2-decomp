#include "common.h"

extern s32 gCardPortLabels[];
extern u8 titleCardTextTexList[];
extern void TextDrawSjisProportional(s32 a, void *b, s32 c, s32 d);
extern s32 gCardPort;
extern s32 D_00187B64;
extern s32 gCardMessages[];
extern void TextDrawSjis(s32 a, void *b, s32 c, s32 d);

void CardDrawPortLabel(s32 i) {
    TextDrawSjisProportional(gCardPortLabels[i], titleCardTextTexList, 0xE, 0x80);
}

void CardSetupText(s32 skip) {
    s32 x = gCardPort;
    s32 unused[8];

    if (skip == 0) {
        D_00187B64 = 0xE800;
        TextDrawSjisProportional(gCardMessages[8], titleCardTextTexList, 0xC, 0x80);
        TextDrawSjisProportional(gCardMessages[2], titleCardTextTexList, 0x10, 0x40);
        TextDrawSjisProportional(gCardMessages[1], titleCardTextTexList, 0xD, 0x80);
        TextDrawSjisProportional(gCardMessages[19], titleCardTextTexList, 0x11, 0x40);
        TextDrawSjisProportional(gCardMessages[0], titleCardTextTexList, 0x12, 0x100);
        TextDrawSjis(gCardMessages[11], titleCardTextTexList, 0x13, 0x100);
        TextDrawSjisProportional(gCardMessages[9], titleCardTextTexList, 0xA, 0x200);
        CardDrawPortLabel(x);
        NO_TAIL_CALL();
    }
}
