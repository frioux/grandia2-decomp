#include "common.h"

u16 func_00265C50(f32 x) {
    u16 i = (s32) x;
    u16 temp_new;
    temp_new = (u16) (i << 4);
    return temp_new | ((s32) ((x - i) * 15.0f));
}
