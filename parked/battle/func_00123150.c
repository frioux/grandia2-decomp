/* Parked: score 20. Point in a turned rectangle; one pair of registers differs. */
#include "common.h"
#include "battle.h"

typedef struct {
    u8 pad0[4];
    s32 angle;
    f32 left, top, right, bottom;
    f32 x, z;
} Area123150;

/* Tests whether a point of the ground is inside a turned rectangle that is
 * widened by `margin`. */
s32 func_00123150(Area123150 *area, Vec3f *point, f32 margin) {
    f32 local[4];
    f32 out[4];
    f32 box[8];

    box[0] = area->left - margin;
    box[1] = area->top - margin;
    box[4] = area->right + margin;
    box[5] = area->bottom + margin;
    ((s32 (*)(void)) *(s32 *)0x10087C)();
    ((void (*)(s32)) *(s32 *)0x100A98)(0);
    ((void (*)(s32, s32)) *(s32 *)0x100924)(0, -area->angle);
    local[0] = point->x - area->x;
    local[2] = point->z - area->z;
    ((void (*)(s32, f32 *, f32 *)) *(s32 *)0x100414)(0, local, out);
    ((void (*)(void)) *(s32 *)0x10080C)();
    return out[0] > box[0] && out[0] < box[4] && out[2] > box[1] && out[2] < box[5];
}
