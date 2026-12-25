#include "common.h"

static inline u8 *inline_fn(void *arg0) {
    return ((u8 *) arg0) + 0x10;
}

void func_001FAC48(void *arg0, void *arg1) {
    if (1) {
        *((f32 *) (((u8 *) arg1) + 0)) = (f32) (*((f32 *) inline_fn(arg0)));
        arg1 = ((u8 *) arg1) + 0x4;
        *((f32 *) arg1) = (f32) (*((f32 *) (((u8 *) arg0) + 0x14)));
        arg1--;
        arg1++;
    }
    *((f32 *) (((u8 *) (arg1 + 0x2)) + 0x2)) = (f32) (*((f32 *) (((u8 *) arg0) + 0x18)));
}
