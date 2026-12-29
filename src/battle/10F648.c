#include "common.h"

/* Turns the offsets a pointer list names into addresses (the Ninja POF0 format).
 * Returns the end of the list, or 0 when it is broken. */
u8 *RelocateByPof0(u32 *base, u8 *list) {
    u32 *p;
    s32 count;
    u8 code;
    s32 offset;
    u32 *start;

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
            p += *list++ | ((code & 0x3F) << 8);
            count -= 2;
            break;
        case 0xC0:
            list++;
            offset = (code & 0x3F) << 24;
            offset += *list++ << 16;
            offset += *list++ << 8;
            offset += *list++;
            count -= 4;
            p += offset;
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
