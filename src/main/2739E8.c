#include "common.h"

extern s32 thTex_Load_Conv(s32, s32, s32, s32, s32);
extern void func_002738E0(s32);
extern void func_00273690(s32, s32);

void func_002739E8(s32 a, s32 b, s32 c) {
    s32 t = thTex_Load_Conv(a, b, 0, c, 0);

    func_002738E0(a);
    func_00273690(a, t);
}
