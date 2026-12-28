#include "common.h"

extern u8 *gMembers;
extern void *gMenuTextTexList;

void TextDrawSjisProportional(u8 *id, void **out, s32 arg2, s32 arg3);

void MenuDrawMemberName(s32 index, s32 arg1) {
    TextDrawSjisProportional(gMembers + index * 0x6C, &gMenuTextTexList, arg1, 0x100);
}
