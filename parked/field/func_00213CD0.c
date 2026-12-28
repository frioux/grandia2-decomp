/* score 445 - same size, register allocation and instruction order differ */
#include "common.h"

extern s32 *D_00249314;

u8 *func_00213CD0(s32 arg0) {
    s32 *base = D_00249314;
    s32 *table = base + base[0];

    if (table[1] < arg0 || arg0 < 0) {
        return 0;
    }
    return (u8 *)base + (table + 1)[arg0 + 1];
}
