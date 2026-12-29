/*
 * Help lines for the tactics and options pages.
 */
#include "common.h"

extern s32 gMenuTacticHelpTexts[];
extern void *gMenuHeadingTexList;
extern s32 gMenuOptionHelpTexts[];

void TextDrawSjisProportional(s32 text, void **texList, s32 line, s32 flags);

void MenuDrawTacticHelp(s32 index) {
    TextDrawSjisProportional(gMenuTacticHelpTexts[index], &gMenuHeadingTexList, 0, 0x200);
}

void MenuDrawOptionHelp(s32 index) {
    TextDrawSjisProportional(gMenuOptionHelpTexts[index], &gMenuHeadingTexList, 0, 0x200);
}
