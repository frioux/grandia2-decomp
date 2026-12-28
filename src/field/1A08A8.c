#include "common.h"
#include "slots.h"

void func_001A08A8(void *dst, u16 value, s32 size) {
    if (size != size / 32 * 32) {
        memset(dst, value, size);
    } else {
        memset(dst, value, size);
    }
}
