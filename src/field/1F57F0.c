#include "common.h"

void func_001F57F0(u8 *p, s16 value) {
    *(s16 *)(p + 0x38) = value;
}

f32 func_001F57F8(u8 *p) {
    return *(f32 *)(p + 0x40);
}

void func_001F5800(u8 *p, f32 value) {
    *(f32 *)(p + 0x40) = value;
}
