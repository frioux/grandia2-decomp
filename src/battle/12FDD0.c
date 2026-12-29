#include "common.h"

typedef struct {
    u8 pad0[0x24];
    s32 objects[1];
} Group12FDD0;

extern s32 fxTraceStrips[];
extern Group12FDD0 *fxUnitTraces[];

void FxTraceSetColors(s32 group, s32 slot, s32 x, s32 y) {
    Group12FDD0 *table;
    s32 index;
    u8 *object;

    table = fxUnitTraces[group];
    if (table != 0) {
        index = table->objects[slot];
        if (index >= 0) {
            object = (u8 *)fxTraceStrips[index];
            *(s32 *)(object + 8) = x;
            *(s32 *)(object + 0xC) = y;
        }
    }
}
