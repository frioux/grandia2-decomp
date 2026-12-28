/* score 290 - 2 instructions more than the disc, so the shape of the code differs */
#include "common.h"

typedef struct {
    s32 used;
    s32 unk4;
    s32 key;
    u8 padC[0x40];
} S21E8B0;

typedef struct {
    s32 count;
    S21E8B0 entries[1];
} S23B140;

extern S23B140 *D_0023B140;

S21E8B0 *func_0021E8B0(s32 arg0) {
    S23B140 *t = D_0023B140;
    S21E8B0 *e = t->entries;
    s32 i;

    for (i = 0; i < t->count; i++, e++) {
        if (e->used != 0 && e->key == arg0) {
            return e;
        }
    }
    return 0;
}
