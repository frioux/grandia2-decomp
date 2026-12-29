/* Parked: score 630 (levers). */
#include "common.h"

u8 *RelocateByPof0(u32 *base, u8 *list) {
    u32 *p;
    u32 *start;
    s32 count;
    u8 code;
    s32 temp_new;
    list += 4;
    do {
        p = base;
    }
    while (0);
    count = *((s32 *) list);
    start = p;
    list += 4;
    temp_new = list[2];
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
                p += (*(list++)) | ((code & 0x3F) << 8);
                count -= 2;
                break;
            case 0xC0:
                list++;
                p += ((((code & 0x3F) << 24) + (list[0] << 16)) + (list[1] << 8)) + temp_new;
                list += 0x1;
                count -= 4;
                break;
            default:
                return 0;
        }
        if ((*p) != 0) {
            *p += (u32) start;
        }
    }
    return list;
}
