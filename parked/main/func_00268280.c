/* score 705, 15 rows differ: 132 bytes against the disc's 144. */
#include "common.h"

typedef struct {
    s32 unk0;
    s16 *chunks;
} M;

s32 func_00268280(M *m) {
    s16 *p = m->chunks;
    s16 head;

    if (p != 0) {
        for (head = *p; head != 0xFF; head = *(u16 *)p) {
            s32 type = head & 0xFF;

            if (type < 8) {
                p += 1;
            } else if (type < 0x10) {
                p += 2;
            } else {
                if (type >= 0x40) {
                    if (head & 0x8000) {
                        return 1;
                    }
                    p += 1;
                } else {
                    p += 1;
                }
                p += *p + 1;
            }
        }
    }
    return 0;
}

