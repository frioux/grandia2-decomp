#include "common.h"
#include "field_menu_state.h"
#include "field_save.h"

extern s32 gMenuOptionsScreenNameText;
extern s32 gMenuOptionTexts[];
extern s32 gMenuTextTexList;
extern s32 gMenuOptionsCursor;
extern s32 gMenuOptionValues[];
extern s32 gMenuOptionOldValues[];

void TextDrawSjisProportional(s32 file, void *slot, s32 offset, s32 size);
void TextDrawSjis(s32 file, void *slot, s32 offset, s32 size);
void MenuDrawOptionHelp(s32 who);

/* draws the options page's texts and takes up the saved choices */
void MenuOptionsSetupText(void) {
    s32 who = gMenuOptionsCursor;
    s32 i;
    s32 line;

    TextDrawSjisProportional(gMenuOptionsScreenNameText, &gMenuTextTexList, 0, 0x100);
    for (i = 0, line = 1; i < 4; i++, line += 3) {
        TextDrawSjisProportional(gMenuOptionTexts[i * 3], &gMenuTextTexList, line, 0x100);
        TextDrawSjisProportional(gMenuOptionTexts[i * 3 + 1], &gMenuTextTexList, line + 1, 0x100);
        TextDrawSjis(gMenuOptionTexts[i * 3 + 2], &gMenuTextTexList, line + 2, 0x100);
    }
    MenuDrawOptionHelp(who);
    for (i = 0; i < 4; i++) {
        if (i != 2 /* the sound mode, read from the console */) {
            gMenuOptionValues[i] = (gSaveData->options & (1 << i)) >> i;
        }
    }
    for (i = 0; i < 4; i++) {
        gMenuOptionOldValues[i] = gMenuOptionValues[i];
        if (i == who) {
            gMenuState.options.value = gMenuOptionValues[i];
        }
    }
}
