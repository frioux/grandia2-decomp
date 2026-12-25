#include "common.h"

typedef struct {
    s16 id;
    u8 pad2[4];
    s16 value;
    u8 pad8[0x64];
} Entry;

typedef struct {
    s32 count;
    Entry *entries;
} Table;

extern Table D_00237238;

s32 func_0019CC98(s32 id, s32 value) {
    s32 i;
    Entry *e;
    s32 n = D_00237238.count;

    for (i = 0; i < n; i++) {
        e = &D_00237238.entries[i];
        if (e->id == id) {
            e->value = value;
            return 1;
        }
    }
    return 0;
}
