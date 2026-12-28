/* score 130 - near miss, registers or instruction order differ */
#include "common.h"

extern s32 *D_00249314;

inline s32 inline_fn(s32 *arg0) {
    return arg0[0];
}

u8 *func_00213CD0(s32 arg0) {
    s32 *base = D_00249314;
    s32 *table = base + inline_fn(base);
    int new_var2;
    u8 *new_var;
    int new_var3;
    unsigned int new_var4;
    new_var4 = 0;
    ;
    new_var2 = 1;
    if ((table[1] < arg0) || (arg0 < ((0, new_var4)))) {
        return 0;
    }
    ;
    return ((u8 *) base) + (table + new_var2)[arg0 + new_var2];
}
