#include "common.h"
#include "battle.h"

u8 *func_0010F9C0(s32 *table, s32 i) {
    if (i >= table[0]) {
        return (u8 *)table;
    }
    return (u8 *)table + table[i * 2 + 1];
}
