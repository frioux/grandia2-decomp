#include "common.h"

u8 *func_0010F648(u32 *base, u8 *list) {
    u32 *p;
    u32 *start;
    s32 count;
    u8 code;

    list += 4;
    p = base;
    count = *(s32 *)list;
    start = p;
    list += 4;
    while (count != 0) {
        code = *list;
        switch (code & 0xC0) {
        case 0x40:
            list++;
            count--;
            p += code & 0x3F;
            break;
        case 0x80:
            list++;
            p += ((code & 0x3F) << 8) | *list++;
            count -= 2;
            break;
        case 0xC0:
            list++;
            p += ((code & 0x3F) << 24) + (list[0] << 16) + (list[1] << 8) + list[2];
            list += 3;
            count -= 4;
            break;
        default:
            return 0;
        }
        if (*p != 0) {
            *p += (u32)start;
        }
    }
    return list;
}
