/* Parked: score 3406. */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct  {
    Vec3 pos;
    Vec3 offset;
} Unk130550Point;
typedef struct  {
    Vec3 *base;
    u8 pad4[8];
    Unk130550Point *points;
    s32 index;
    s32 count;
} Unk16F2E8;
extern Unk16F2E8 *D_0016F2E8[];

void FxTraceSparkUpdate(s32 unused, s32 slot) {
    s32 i;
    for (i = 0; i < 0x10; i++) {
        Unk16F2E8 *e = D_0016F2E8[i];
        Vec3 d;
        if (e == ((void *) 0)) {
            continue;
        }
        d.x = -e->points[slot].pos.x;
        d.y = -e->points[slot].pos.y;
        d.z = -e->points[slot].pos.z;
        if ((++e->index) >= e->count) {
            e->index = 0;
        }
        do {
        }
        while (0);
        e->points[e->index].pos = *e->base;
        d.x += e->base->x;
        d.y += e->base->y;
        d.z += e->base->z;
        e->points[e->index].offset = d;
        ((void (*)()) (*((s32 *) 0x100AA4)))();
    }
}
