#include "common.h"

extern s32 D_002388A0[];
extern void *D_002397E0;

void TextDrawSjisProportional(s32 id, void **out, s32 arg2, s32 arg3);

void func_001A58B0(s32 index) {
    TextDrawSjisProportional(D_002388A0[index], &D_002397E0, 0, 0x200);
}
