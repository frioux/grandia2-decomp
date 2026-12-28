#include "common.h"

extern s32 D_00238878[];
extern void *D_002397E0;

void TextDrawSjisProportional(s32 id, void **out, s32 arg2, s32 arg3);

void func_001A5888(s32 index) {
    TextDrawSjisProportional(D_00238878[index], &D_002397E0, 0, 0x200);
}
