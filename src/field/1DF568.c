#include "common.h"

typedef struct {
    f32 center[3];
    f32 radius;
} Circle;

s32 MapCollPushCircle(f32 *, f32, f32 *, f32 *, f32);

/* Keeps a circle of radius r moving by v from pos out of a round wall. */
s32 MapBorderSlideCircle(Circle *wall, f32 *v, f32 *pos, f32 r) {
    return MapCollPushCircle(wall->center, wall->radius, v, pos, r);
}
