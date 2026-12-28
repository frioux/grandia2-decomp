/* score 190 - same size, register allocation and instruction order differ */
#pragma nosched
#include "common.h"

typedef struct {
    s32 unk0;
    u8 pad4[0x48];
} S21E870;

typedef struct {
    s32 count;
    S21E870 entries[1];
} S23B140;

extern S23B140 *D_0023B140;

S21E870 *func_0021E870(void) {
    S23B140 *t = D_0023B140;
    S21E870 *e = t->entries;
    s32 i;

    for (i = 0; i < t->count; i++, e++) {
        if (e->unk0 == 0) {
            return e;
        }
    }
    return 0;
}
