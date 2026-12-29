#include "common.h"
#pragma nosched

typedef struct  {
    s32 unk0;
    u8 pad4[0x48];
} S21E870;
typedef struct  {
    s32 count;
    S21E870 entries[1];
} S23B140;
extern S23B140 *gPartTexTable;

S21E870 *PartTexFindFree(void) {
    S23B140 *t = gPartTexTable;
    s32 n = t->count;
    s32 i;

    for (i = 0; i < n; i++) {
        S21E870 *e = &t->entries[i];

        if (e->unk0 == 0) {
            return e;
        }
    }
    return 0;
}
