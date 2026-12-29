#include "common.h"

typedef struct  {
    s32 used;
    s32 unk4;
    s32 key;
    u8 padC[0x40];
} S21E8B0;
typedef struct  {
    s32 count;
    S21E8B0 entries[1];
} S23B140;
extern S23B140 *gPartTexTable;

S21E8B0 *PartTexFind(s32 key) {
    S23B140 *t = gPartTexTable;
    s32 n = t->count;
    s32 i;

    for (i = 0; i < n; i++) {
        S21E8B0 *e = &t->entries[i];

        if (e->used && e->key == key) {
            return e;
        }
    }
    return 0;
}
