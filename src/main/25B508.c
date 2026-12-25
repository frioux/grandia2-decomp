#include "common.h"

extern s32 func_002745D8(s32);
extern s32 thTex_Load_Conv(s32, s32, s32, s32, s32);
extern void func_00273690(s32, s32);

void func_0025B508(void) {
}

s32 func_0025B510(s32 a, s32 b) {
    s32 tex = func_002745D8(a);

    func_00273690(tex, thTex_Load_Conv(tex, b, 0, 0, 0));
    return 1;
}
