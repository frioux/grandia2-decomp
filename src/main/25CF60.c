#include "common.h"

extern u8 *func_002745D8(s32);

void func_0025CF60(s32 a, s32 value) {
    *(s32 *)(func_002745D8(a) + 4) = value;
}
