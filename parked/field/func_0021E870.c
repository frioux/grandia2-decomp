/* score 45 - near miss, registers or instruction order differ */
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
extern S23B140 *D_0023B140;

S21E870 *func_0021E870(void) {
    S21E870 *e;
    S23B140 *t = D_0023B140;
    s32 i;
    S21E870 (*new_var)[1];
    for (i = 0; i < t->count; i++, e++) {
        new_var = &t->entries;
        if (e->unk0 == 0) {
            e = *new_var;
            return e;
        }
    }
    return 0;
}
