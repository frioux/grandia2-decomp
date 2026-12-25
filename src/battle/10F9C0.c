#include "common.h"
#include "battle.h"

extern u8 *func_0010F9C0(s32 *table, s32 i);
extern void *func_0010F410(s32 size);

u8 *func_0010F9C0(s32 *table, s32 i) {
    if (i >= table[0]) {
        return (u8 *)table;
    }
    return (u8 *)table + table[i * 2 + 1];
}

void *func_0010F9E8(s32 *table, s32 i) {
    s32 size;
    void *block;

    if (i >= table[0] || (size = table[i * 2 + 2]) == 0) {
        return 0;
    }
    block = func_0010F410(size);
    mMemCopy32(block, func_0010F9C0(table, i), size / 32 + 0);
    return block;
}
