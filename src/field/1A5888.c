#include "common.h"

extern s32 gMenuTacticHelpTexts[];
extern void *gMenuHeadingTexList;

void TextDrawSjisProportional(s32 text, void **texList, s32 line, s32 flags);

void MenuDrawTacticHelp(s32 index) {
    TextDrawSjisProportional(gMenuTacticHelpTexts[index], &gMenuHeadingTexList, 0, 0x200);
}
