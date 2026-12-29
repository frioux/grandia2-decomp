#include "common.h"

extern s32 D_00238878[];
extern void *gMenuHeadingTexList;

void TextDrawSjisProportional(s32 id, void **out, s32 arg2, s32 arg3);

void MenuDrawTacticHelp(s32 index) {
    TextDrawSjisProportional(D_00238878[index], &gMenuHeadingTexList, 0, 0x200);
}
