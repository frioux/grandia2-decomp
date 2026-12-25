#include "common.h"

typedef struct {
    u8 pad0[0x24];
    s32 objects[1];
} Group12FDD0;

extern s32 D_0016F278[];
extern Group12FDD0 *D_0016F2B8[];

void func_0012FDD0(s32 group, s32 slot, s32 x, s32 y) {
    Group12FDD0 *table;
    s32 index;
    u8 *object;

    table = D_0016F2B8[group];
    if (table != 0) {
        index = table->objects[slot];
        if (index >= 0) {
            object = (u8 *)D_0016F278[index];
            *(s32 *)(object + 8) = x;
            *(s32 *)(object + 0xC) = y;
        }
    }
}
