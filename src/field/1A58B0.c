#include "common.h"

extern s32 D_002388A0[];
extern void *gMenuHeadingTexList;

void TextDrawSjisProportional(s32 id, void **out, s32 arg2, s32 arg3);

void MenuDrawOptionHelp(s32 index) {
    TextDrawSjisProportional(D_002388A0[index], &gMenuHeadingTexList, 0, 0x200);
}
