#include "common.h"

void TextFill(void *dst, u16 value, s32 size) {
    if (size != size / 32 * 32) { /* matching quirk: both arms are the same */
        (*(s32 (**)(void *, u16, s32))0x10199C)(dst, value, size);
    } else {
        (*(s32 (**)(void *, u16, s32))0x10199C)(dst, value, size);
    }
}
