#include "common.h"

void func_0018A528(u8 *p, s16 value) {
    *(s16 *)(p + 0x38) = value;
}

f32 func_0018A530(u8 *p) {
    return *(f32 *)(p + 0x40);
}

void func_0018A538(u8 *p, f32 value) {
    *(f32 *)(p + 0x40) = value;
}
