#include "common.h"
#include "battle.h"

extern f32 D_001655E8[];
extern f32 D_00164B60[];

void func_001218A8(f32 x, f32 y, f32 z, f32 w, f32 t) {
    f32 *v = D_00164B60;

    *v++ = x * t + D_001655E8[0] * (1.0f - t);
    *v++ = y * t + D_001655E8[1] * (1.0f - t);
    *v++ = z * t + D_001655E8[2] * (1.0f - t);
    *v = w * t + D_001655E8[3] * (1.0f - t);
}

typedef struct {
    u8 pad0[0x14];
    Vec3f target;
} View00121920;

typedef struct {
    u8 pad0[0x3C];
    Vec3f direction;
} Light00121920;

typedef struct {
    u8 pad0[0x10];
    f32 slantX;
    u8 pad14[4];
    f32 slantZ;
} Shadow00121920;

extern Light00121920 D_00164B50;
extern Vec3f D_0016D750;
extern View00121920 D_001655E8_view asm("D_001655E8");
extern Shadow00121920 D_00164E58;

/* Sets the light between the given direction and the one the view holds, t of
 * the way to the given one, and the slant of the shadows under it. */
void func_00121920(f32 x, f32 y, f32 z, f32 t) {
    Vec3f given;
    Vec3f held;

    given.x = x;
    given.y = y;
    given.z = z;
    held.x = D_001655E8_view.target.x;
    held.y = D_001655E8_view.target.y;
    held.z = D_001655E8_view.target.z;
    (*(void (**)(Vec3f *))0x100AA4)(&given);
    (*(void (**)(Vec3f *))0x100AA4)(&held);
    D_0016D750.x = D_00164B50.direction.x = given.x * t + held.x * (1.0f - t);
    D_0016D750.y = D_00164B50.direction.y = given.y * t + held.y * (1.0f - t);
    D_0016D750.z = D_00164B50.direction.z = given.z * t + held.z * (1.0f - t);
    D_00164E58.slantX = -D_0016D750.x / D_0016D750.y;
    D_00164E58.slantZ = -D_0016D750.z / D_0016D750.y;
}
