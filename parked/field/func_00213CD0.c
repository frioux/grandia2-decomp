/* score 10 - operand order of the last index addu */
#include "common.h"

extern s32 *D_00249314;

u8 *func_00213CD0(s32 index) {
    s32 *base = D_00249314;
    s32 *table = base + base[0];
    s32 *p = table + 1;

    if (p[0] < index) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    return (u8 *) base + p[index + 1];
}
