#include "common.h"

void func_0017F1C0(void *dst, u16 value, s32 size) {
    if (size != size / 32 * 32) {
        (*(s32 (**)(void *, u16, s32))0x10199C)(dst, value, size);
    } else {
        (*(s32 (**)(void *, u16, s32))0x10199C)(dst, value, size);
    }
}
