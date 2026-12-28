#include "common.h"

typedef struct Area1C {
    u8 pad0[0x1C];
} Area1C;

typedef struct Area1CTable {
    s32 count;
    Area1C areas[1];
} Area1CTable;

extern Area1CTable *D_002471A8;

/* The area of an index, or nothing when there is none. */
Area1C *func_001F3BD0(s32 arg) {
    s32 i = (s16)arg;
    s32 n;

    /* n is read unset. Both arms are the same, and the test keeps the second
     * copy of the index that the original has. */
    if (n) {
        n = i;
    } else {
        n = i;
    }
    if (n < 0 || n >= D_002471A8->count) {
        return 0;
    }
    return &D_002471A8->areas[n];
}
