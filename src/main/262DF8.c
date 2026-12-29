#include "common.h"

s32 thCnkVlistHasVertexNF(s16 *p) {
    s32 type = *p++;
    u16 size;

    if (type != 0xFF) {
        do {
            size = *(u16 *)p;
            p += 3;
            if ((type & 0xFF) == 0x2C) {
                return 1;
            }
            p = (s16 *)((u8 *)p + (size * 4 - 4));
            type = *p++;
        } while (type != 0xFF);
    }
    return 0;
}
