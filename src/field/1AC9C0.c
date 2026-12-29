#include "common.h"

extern s32 D_00238794;
extern s32 D_002388B0[];
extern s32 gMenuTextTexList;
extern s32 D_00237368;
extern s32 gMenuState[];
extern u8 *gSaveData;
extern s32 D_00246868[];
extern s32 D_00246888[];

void TextDrawSjisProportional(s32 file, void *slot, s32 offset, s32 size);
void TextDrawSjis(s32 file, void *slot, s32 offset, s32 size);
void MenuDrawOptionHelp(s32 who);

void MenuOptionsSetupText(void) {
    s32 who = D_00237368;
    s32 i;
    s32 line;

    TextDrawSjisProportional(D_00238794, &gMenuTextTexList, 0, 0x100);
    for (i = 0, line = 1; i < 4; i++, line += 3) {
        TextDrawSjisProportional(D_002388B0[i * 3], &gMenuTextTexList, line, 0x100);
        TextDrawSjisProportional(D_002388B0[i * 3 + 1], &gMenuTextTexList, line + 1, 0x100);
        TextDrawSjis(D_002388B0[i * 3 + 2], &gMenuTextTexList, line + 2, 0x100);
    }
    MenuDrawOptionHelp(who);
    for (i = 0; i < 4; i++) {
        if (i != 2) {
            D_00246868[i] = (*(u16 *)(gSaveData + 0x20) & (1 << i)) >> i;
        }
    }
    for (i = 0; i < 4; i++) {
        D_00246888[i] = D_00246868[i];
        if (i == who) {
            gMenuState[43] = D_00246868[i];
        }
    }
}
