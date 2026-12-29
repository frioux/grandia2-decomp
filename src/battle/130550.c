#include "common.h"
#include "slots.h"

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
    Point00130550 *volatile points;     /* read again for each use */
    s32 index;
    s32 count;
} Trail00130550;

extern Trail00130550 *pointTrails[];

/* Slides each weapon trail one step: the next point is where its base is now,
   with the direction it moved in. */
void PointTrailsUpdate(void) {
    Trail00130550 *e;
    f32 x, y, z;
    f32 *from;
    f32 *to;
    Vec00130550 *offset;
    s32 i;

    for (i = 0; i < 16; i++) {
        e = pointTrails[i];
        if (e != NULL) {
            from = &e->points[e->index].pos.x;
            x = -*from++;
            y = -*from++;
            z = -*from;
            if (++e->index >= e->count) {
                e->index = 0;
            }
            e->points[e->index].pos = *e->base;
            to = &e->base->x;
            x += *to++;
            y += *to++;
            z += *to;
            offset = &e->points[e->index].offset;
            to = &offset->x;
            *to++ = x;
            *to++ = y;
            *to = z;
            (*(void (**)(Vec00130550 *))njUnitVectorSlot)(offset);
        }
    }
}
