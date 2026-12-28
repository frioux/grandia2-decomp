#include "common.h"

extern s32 D_00238730[];
extern void *D_002397D8;

void TextDrawSjisProportional(s32 id, void **out, s32 arg2, s32 arg3);

void func_001ACB18(s32 index) {
    TextDrawSjisProportional(D_00238730[index], &D_002397D8, 0xA, 0x80);
}
