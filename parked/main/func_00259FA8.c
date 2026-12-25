/* score 355, 8 rows differ: 128 bytes against the disc's 124. */
#include "common.h"

typedef struct {
    u8 d[8];
} __attribute__((packed)) Name;

u32 *func_00259FA8(Name *name, u32 *size, u32 *p) {
    u32 tag;

    *size = -1;
    do {
        tag = *p;
        if (tag == 0x54525650) {
            p += 2;
            *name = *(Name *)p;
            p += 2;
        } else if (tag == 0x58494247) {
            u32 n = *++p;

            *size = *++p;
            p = (u32 *)((u8 *)p + ((n >> 2) << 2));
        } else {
            return 0;
        }
    } while (tag != 0x54525650);
    return p;
}

