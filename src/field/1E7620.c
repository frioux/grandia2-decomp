#include "common.h"

void func_001E7620(u8 *p, s16 value) {
    *(s16 *)(p + 0x38) = value;
}

f32 func_001E7628(u8 *p) {
    return *(f32 *)(p + 0x40);
}

void func_001E7630(u8 *p, f32 value) {
    *(f32 *)(p + 0x40) = value;
}
