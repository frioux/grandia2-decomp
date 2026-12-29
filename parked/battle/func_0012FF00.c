/* Parked: score 1385. The same loops, with other registers and another strength reduction in the last one. */
#include "common.h"
#include "slots.h"

typedef struct {
    f32 x, y, z;
    u8 color[4];
} Vertex0012FF00;

typedef struct {
    f32 x, y, z;
} Point0012FF00;

typedef struct {
    Point0012FF00 top;
    Point0012FF00 bottom;
} Edge0012FF00;

typedef struct {
    s32 head;               /* +0x0, the newest edge */
    s32 capacity;
    u8 from[4];             /* +0x8 */
    u8 to[4];               /* +0xC */
    s32 count;              /* +0x10 */
    u8 pad14[8];
    Edge0012FF00 *edges;    /* +0x1C */
} Trail0012FF00;

extern void *func_0010F410(s32);
extern void BattleFree(void *);

/* Draws the ribbon of a weapon swing: the newest edges, fading and narrowing. */
void func_0012FF00(Trail0012FF00 *trail) {
    Vertex0012FF00 *strip;
    Vertex0012FF00 *out;
    Edge0012FF00 *edge;
    f32 *dst;
    f32 *src;
    f32 t;
    f32 rest;
    f32 narrow;
    s32 i;
    s32 index;

    if (trail->count < 2) {
        return;
    }
    strip = func_0010F410(trail->count << 5);
    out = strip;
    for (i = trail->count - 1; i >= 0; i--) {
        t = (f32)i / (f32)(trail->count - 1);
        rest = 1.0f - t;
        out[0].color[3] = (s32)(trail->from[3] * t + trail->to[3] * rest);
        out[0].color[2] = (s32)(trail->from[2] * t + trail->to[2] * rest);
        out[0].color[1] = (s32)(trail->from[1] * t + trail->to[1] * rest);
        out[0].color[0] = (s32)(trail->from[0] * t + trail->to[0] * rest);
        t *= t;
        rest = 1.0f - t;
        out[1].color[3] = (s32)(trail->from[3] * t + trail->to[3] * rest);
        out[1].color[2] = (s32)(trail->from[2] * t + trail->to[2] * rest);
        out[1].color[1] = (s32)(trail->from[1] * t + trail->to[1] * rest);
        out[1].color[0] = (s32)(trail->from[0] * t + trail->to[0] * rest);
        out += 2;
    }
    index = trail->head;
    out = strip;
    i = trail->count - 1;
    edge = &trail->edges[index];
    dst = (f32 *)out;
    src = (f32 *)edge;
    while (i >= 0 && index >= 0) {
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        dst++;
        narrow = (1.0f - (f32)i / (f32)(trail->count - 1)) * 0.5f;
        *dst++ = src[0] + (src[-3] - src[0]) * narrow;
        src++;
        *dst++ = src[0] + (src[-3] - src[0]) * narrow;
        src++;
        *dst++ = src[0] + (src[-3] - src[0]) * narrow;
        src -= 11;
        dst++;
        i--;
        index--;
    }
    src = (f32 *)&trail->edges[trail->capacity - 1];
    while (i >= 0) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        narrow = (1.0f - (f32)i / (f32)(trail->count - 1)) * 0.5f;
        dst[4] = src[3] + (src[0] - src[3]) * narrow;
        dst[5] = src[4] + (src[1] - src[4]) * narrow;
        dst[6] = src[5] + (src[2] - src[5]) * narrow;
        dst += 8;
        src -= 6;
        i--;
    }
    (*(void (**)(Vertex0012FF00 *, s32))njDrawPolygon3DExSetDataSlot)(strip, trail->count * 2);
    BattleFree(strip);
}
