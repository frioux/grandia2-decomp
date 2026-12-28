/* score 110. The disc copies the sign-extended index into a1 before the
 * first branch and multiplies from a1. */
#include "common.h"

typedef struct Area1C {
    u8 pad0[0x1C];
} Area1C;

typedef struct Area1CTable {
    s32 count;
    Area1C areas[1];
} Area1CTable;

extern Area1CTable *D_002471A8;

Area1C *func_001F3BD0(s32 arg) {
    s32 i = (s16)arg;
    if (i < 0 || i >= D_002471A8->count) {
        return 0;
    }
    return &D_002471A8->areas[i];
}
