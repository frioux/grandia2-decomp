/* score 1695 - 4 instructions fewer than the disc, so the shape of the code differs */
#include "common.h"

typedef struct {
    s32 unk0;
    s16 *code;
} S234540;

s32 ModelChunkTriCount(S234540 *arg0) {
    s16 *p;
    s32 total = 0;
    s32 op;
    s32 count;
    s32 i;
    s32 kind;
    s32 type;
    s32 n;

    if (arg0 != 0 && (p = arg0->code) != 0) {
        while (*p != 0xFF) {
            op = *p++ & 0xFF;
            if (op >= 8) {
                if (op < 0x10) {
                    p++;
                } else if (op < 0x40) {
                    p += *p + 1;
                } else {
                    if (op == 0x40) {
                        type = 1;
                    }
                    if ((u32)(op - 0x41) > 1) {
                        type = 3;
                    }
                    kind = *(u16 *)p >> 14;
                    count = *(u16 *)p & 0x3FFF;
                    p++;
                    for (i = 0; i < count; i++) {
                        n = *p++;
                        if (n < 0) {
                            n = -n;
                        }
                        total += n - 2;
                        p += (type + kind) * (n - 2) + type * 2;
                    }
                }
            }
        }
    }
    return total;
}
