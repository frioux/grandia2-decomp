#include "common.h"

extern u8 *D_0023A360;
extern void *D_002397D8;

void TextDrawSjisProportional(u8 *id, void **out, s32 arg2, s32 arg3);

void MenuDrawMemberName(s32 index, s32 arg1) {
    TextDrawSjisProportional(D_0023A360 + index * 0x6C, &D_002397D8, arg1, 0x100);
}
