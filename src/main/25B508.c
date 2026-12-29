#include "common.h"

extern s32 thTexListGetNum(s32);
extern s32 thTex_Load_Conv(s32, s32, s32, s32, s32);
extern void thTexLoadImage(s32, s32);

void func_0025B508(void) {
}

s32 njReLoadTextureNum(s32 a, s32 b) {
    s32 tex = thTexListGetNum(a);

    thTexLoadImage(tex, thTex_Load_Conv(tex, b, 0, 0, 0));
    return 1;
}
