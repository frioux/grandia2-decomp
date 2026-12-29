#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    Vec3 pos;
    s32 index;
} Unk12FEA8Point;

typedef struct {
    Vec3 pos;
    f32 w;
} Unk12FEA8Slot;

typedef struct {
    u8 pad0[0x2C];
    s32 unk2C[4];
    Unk12FEA8Slot slots[1];
} Unk16F2B8;

extern Unk16F2B8 *fxUnitTraces[];

void FxTraceSetPoint(s32 i, Unk12FEA8Point *point) {
    Unk16F2B8 *p = fxUnitTraces[i];

    if (p != NULL) {
        p->unk2C[point->index] = 0;
        p->slots[point->index].pos = point->pos;
    }
}
