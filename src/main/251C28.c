#include "common.h"

void func_00251C28(u8 *base, s32 column, s32 row, s16 value) {
    *(s16 *)(base + (row << 11) + (column << 1)) = value;
}
