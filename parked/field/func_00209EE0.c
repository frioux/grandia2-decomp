/* score 290 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} S209EE0;
typedef struct  {
    s32 count;
    S209EE0 entries[1];
} S209EE0List;
typedef struct  {
    u8 pad0[0x18];
    S209EE0List *list;
} S23A878;
extern S23A878 *D_0023A878;

S209EE0 *func_00209EE0(s32 arg0, s32 arg1) {
    S209EE0List *list = D_0023A878->list;
    S209EE0List *new_var3;
    s32 n = list->count++;
    s32 new_var2;
    S209EE0List *new_var4;
    S209EE0 *new_var;
    list->entries[n].unkC = 0;
    list->entries[n].unk4 = arg0;
    (new_var4 = list)->entries[n].unk8 = arg1;
    do {
    }
    while (0);
    new_var2 = n;
    new_var4->entries[n].unk14 = 0;
    if (!list) {
    }
    new_var3 = new_var4;
    new_var3->entries[new_var2].unk10 = (new_var2 = 0);
    return new_var = &new_var3->entries[new_var2];
}
