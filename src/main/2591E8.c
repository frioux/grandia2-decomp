#include "common.h"

extern s32 func_00268EE8(s32, void *, s32);

void func_002591E8(void *arg0, s32 arg1) {
    if (func_00268EE8(4, arg0, arg1) == 0) {
        *((f32 *) (((u8 *) arg0) + 0)) = 1.0f;
        *((f32 *) (((u8 *) arg0) + 4)) = 1.0f;
        *((f32 *) (((u8 *) arg0) + 8)) = 1.0f;
    }
}
