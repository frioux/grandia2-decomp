/* score 10 - near miss, registers or instruction order differ */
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
extern S23B140 *D_0023B140;

S21E8B0 *func_0021E8B0(s32 arg0) {
    S23B140 *t = D_0023B140;
    s32 new_var2;
    s32 new_var;
    S21E8B0 *e;
    s32 i;
    new_var2 = t->count;
    for (i = 0; i < new_var2; i++, e++) {
        new_var = e->used;
        e = t->entries;
        if ((new_var != 0) && (e->key == arg0)) {
            return e;
        }
    }
    return 0;
}
