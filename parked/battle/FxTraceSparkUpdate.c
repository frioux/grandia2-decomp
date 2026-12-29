#include "common.h"
#include "slots.h"

/* Parked: score 735. Slides each weapon trail one step; the float registers and two pointer reads differ. */

typedef struct {
    f32 x, y, z;
} Vec00130550;

typedef struct {
    Vec00130550 pos;
    Vec00130550 offset;
} Point00130550;

typedef struct {
    Vec00130550 *base;
    u8 pad4[8];
    Point00130550 *points;
    s32 index;
    s32 count;
} Trail00130550;

extern Trail00130550 *D_0016F2E8[] asm("D_0016F2E8");

#define Notify (*(void (**)(Vec00130550 *))njUnitVectorSlot)

void FxTraceSparkUpdate(void) {
    Trail00130550 *e;
    Vec00130550 *v;
    f32 x, y, z;
    f32 *f;
    s32 i;

    for (i = 0; i < 16; i++) {
        e = D_0016F2E8[i];
        if (e != 0) {
            v = &e->points[e->index].pos;
            x = -v->x;
            y = -v->y;
            z = -v->z;
            if (++e->index >= e->count) {
                e->index = 0;
            }
            e->points[e->index].pos = *e->base;
            x += e->base->x;
            y += e->base->y;
            z += e->base->z;
            v = &e->points[e->index].offset;
            v->x = x;
            v->y = y;
            v->z = z;
            Notify(v);
        }
    }
}
