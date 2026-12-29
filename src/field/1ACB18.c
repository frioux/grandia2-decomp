#include "common.h"

extern s32 D_00238730[];
extern void *gMenuTextTexList;

void TextDrawSjisProportional(s32 id, void **out, s32 arg2, s32 arg3);

void MenuDrawCardMessage(s32 index) {
    TextDrawSjisProportional(D_00238730[index], &gMenuTextTexList, 0xA, 0x80);
}
