#include "common.h"

extern s32 gMenuOptionHelpTexts[];
extern void *gMenuHeadingTexList;

void TextDrawSjisProportional(s32 text, void **texList, s32 line, s32 flags);

void MenuDrawOptionHelp(s32 index) {
    TextDrawSjisProportional(gMenuOptionHelpTexts[index], &gMenuHeadingTexList, 0, 0x200);
}
