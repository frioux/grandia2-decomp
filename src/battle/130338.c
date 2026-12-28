#include "common.h"
#include "battle.h"

typedef struct {
    Vec3f position;
    s32 unkC;
    s32 unk10;
    f32 unk14;
} Point130338;

typedef struct {
    Vec3f *source;
    f32 *scale;
    f32 own_scale;
    Point130338 *points;
    s32 unk10;
    s32 count;
    s32 total;
    s32 arg;
    s32 x;
    s32 y;
    u32 colour;
    s32 unk2C;
} Trail130338;

extern Trail130338 *D_16F2E8[];
extern void *func_0010F410(s32);

/* Makes a trail of points at a place, giving its slot, or -1 when all are used. */
s32 PointTrailCreate(Vec3f *source, f32 *scale, s32 count, s32 arg, f32 x, f32 y) {
    s32 slot;
    Trail130338 *trail;
    Point130338 *point;
    s32 i;

    for (slot = 0; slot < 16 && D_16F2E8[slot] != NULL; slot++) {
    }
    if (slot >= 16) {
        return -1;
    }
    trail = func_0010F410(0x30);
    trail->source = source;
    D_16F2E8[slot] = trail;
    if (scale == NULL) {
        trail->scale = &trail->own_scale;
        trail->own_scale = 1.0f;
    } else {
        trail->scale = scale;
    }
    trail->x = x;
    trail->y = y;
    trail->arg = arg;
    trail->unk10 = 0;
    trail->total = count;
    trail->count = count;
    trail->colour = 0xFFC0C0FF;
    trail->unk2C = 0xC0;
    point = func_0010F410(count * 0x18);
    trail->points = point;
    for (i = count; i > 0; i--, point++) {
        point->position = *source;
        point->unkC = 0;
        point->unk10 = 0;
        point->unk14 = 1.0f;
    }
    return slot;
}
