/* near: the disc copies the index to a1 before the range test. */
#include "common.h"

typedef struct {
    u8 data[0x1C];
} Entry;

typedef struct {
    s32 count;
    Entry entries[1];
} Table;

static inline Entry *EntryAt(s32 index) {
    Table *table;

    if (index < 0 || index >= (table = *(Table **) 0x2471A8)->count) {
        return NULL;
    }
    return &table->entries[index];
}

Entry *func_001F3BD0(s16 index) {
    return EntryAt(index);
}
