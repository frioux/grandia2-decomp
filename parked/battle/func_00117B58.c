#include "common.h"

s32 func_00117B58(u8 *p) {
    s32 size = 0;
    u8 code;
    s32 count;

    while (1) {
        code = *p;
        if (code < 8) {
            p += 2;
            size++;
        } else if (code < 16) {
            p += 4;
            size += 2;
        } else if (code == 0xFF) {
            break;
        } else {
            p += 2;
            size += 2;
            count = *(s16 *)p;
            size += count;
            p += count * 2 + 2;
        }
    }
    return size + 1;
}
