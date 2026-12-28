/* Parked: score 1846. */
#include "common.h"
#include "battle.h"

typedef struct {
    u8 pad0[0x14];
    Vec3f from;
    Vec3f to;
} View1104F8;

extern View1104F8 D_001104F8_view asm("D_001656E8");

/* Puts the sound listener where the view looks, facing as the view does. */
void func_001104F8(void) {
    Vec3f place;
    f32 facing[4];
    Vec3f direction;
    View1104F8 *view = &D_001104F8_view;

    place = view->to;
    direction.x = view->to.x - view->from.x;
    direction.y = view->to.y - view->from.y;
    direction.z = view->to.z - view->from.z;
    ((void (*)(Vec3f *)) *(s32 *)0x100AA4)(&direction);
    *(Vec3f *)facing = direction;
    facing[3] = 0.0f;
    ((void (*)(Vec3f *, f32 *)) *(s32 *)0x102228)(&place, facing);
}
