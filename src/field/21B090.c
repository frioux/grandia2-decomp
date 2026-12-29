#include "common.h"

typedef struct {
    s32 unk0;
    s16 *code;
} S234540;

/* how many triangles the strips of a chunk list make */
s32 ModelChunkTriCount(S234540 *model) {
    s16 *p;
    s32 total;
    s32 code;
    s32 count;
    s32 i;
    s32 mode;
    s32 type;
    s32 n;
    u16 head;

    if (model == NULL) {
        return 0;
    }
    p = model->code;
    if (p == NULL) {
        return 0;
    }
    total = 0;
    while ((code = *p++) != 0xFF) {
        code &= 0xFF;
        if (code < 8) {
            continue;
        }
        if (code < 0x10) {
            p++;
            continue;
        }
        if (code < 0x40) {
            p += *p + 1;
            continue;
        }
        if (code == 0x40) {
            type = 1;
        }
        if (code == 0x41 || code == 0x42) {
            type = 3;
        }
        p++;
        head = *(u16 *) p++;
        count = head & 0x3FFF;
        mode = head >> 14;
        for (i = 0; i < count; i++) {
            n = -*p;
            if (*p >= 0) {
                n = *p;
            }
            p++;
            total += n - 2;
            p += (n - 2) * (type + mode) + type * 2;
        }
    }
    return total;
}
