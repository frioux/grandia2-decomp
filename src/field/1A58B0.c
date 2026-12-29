#include "common.h"

extern s32 gMenuOptionHelpTexts[];
extern void *gMenuHeadingTexList;

void TextDrawSjisProportional(s32 id, void **out, s32 arg2, s32 arg3);

void MenuDrawOptionHelp(s32 index) {
    TextDrawSjisProportional(gMenuOptionHelpTexts[index], &gMenuHeadingTexList, 0, 0x200);
}
