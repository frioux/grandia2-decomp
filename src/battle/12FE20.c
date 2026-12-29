#include "common.h"

typedef struct {
    s32 x;
    s32 y;
} Pair12FE20;

typedef struct {
    u8 pad0[0x24];
    s32 objects[1];
} Group12FDD0;

extern s32 fxTraceStrips[];
extern Group12FDD0 *fxUnitTraces[];
extern Pair12FE20 fxTraceColors[];

void FxTraceSetColorKind(s32 group, s32 slot, s32 cell) {
    Group12FDD0 *table;
    s32 index;
    u8 *object;

    table = fxUnitTraces[group];
    if (table != 0) {
        index = table->objects[slot];
        if (index >= 0) {
            object = (u8 *)fxTraceStrips[index];
            *(s32 *)(object + 8) = fxTraceColors[cell].x;
            *(s32 *)(object + 0xC) = fxTraceColors[cell].y;
            if (cell < 0x20) {
                *(s32 *)(object + 0x18) = 0;
                return;
            }
            *(s32 *)(object + 0x18) = 1;
        }
    }
}
