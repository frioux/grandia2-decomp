#include "common.h"

extern void func_00272C20(s32 *, s32, s32, s32);

void njSetTextureInfo(s32 *out, s32 first, s32 b, s32 c, s32 d) {
    *out = first;
    func_00272C20(out + 1, b, c, d);
}
