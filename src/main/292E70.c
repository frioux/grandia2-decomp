#include "common.h"

extern s32 *func_00292BC8(s32, s32, s32, s32, s32, s32, s32, s32);

void func_00292E70(s32 a, s32 b, s32 c, s32 d) {
    *func_00292BC8(a, b, c, 0, 0, d, 0, 0) = 4;
}
