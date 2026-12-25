#include "common.h"

extern void func_0025FF40(s32, s32, s32, s32);

void func_0025C5D0(u32 color) {
    func_0025FF40((color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF, color >> 24);
}
