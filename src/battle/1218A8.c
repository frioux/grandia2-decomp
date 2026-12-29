#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

extern f32 envStageParam[];
extern f32 btlLightSun[];

void EnvLightBlendColor(f32 x, f32 y, f32 z, f32 w, f32 t) {
    f32 *v = btlLightSun;

    *v++ = x * t + envStageParam[0] * (1.0f - t);
    *v++ = y * t + envStageParam[1] * (1.0f - t);
    *v++ = z * t + envStageParam[2] * (1.0f - t);
    *v = w * t + envStageParam[3] * (1.0f - t);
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

extern Light00121920 btlLight;
extern Vec3f envShadowLightDir;
extern View00121920 D_001655E8_view asm("envStageParam");
extern Shadow00121920 envShadowMatrix;

/* Sets the light between the given direction and the one the view holds, t of
 * the way to the given one, and the slant of the shadows under it. */
void EnvLightBlendDirection(f32 x, f32 y, f32 z, f32 t) {
    Vec3f given;
    Vec3f held;

    given.x = x;
    given.y = y;
    given.z = z;
    held.x = D_001655E8_view.target.x;
    held.y = D_001655E8_view.target.y;
    held.z = D_001655E8_view.target.z;
    njUnitVector(&given);
    njUnitVector(&held);
    envShadowLightDir.x = btlLight.direction.x = given.x * t + held.x * (1.0f - t);
    envShadowLightDir.y = btlLight.direction.y = given.y * t + held.y * (1.0f - t);
    envShadowLightDir.z = btlLight.direction.z = given.z * t + held.z * (1.0f - t);
    envShadowMatrix.slantX = -envShadowLightDir.x / envShadowLightDir.y;
    envShadowMatrix.slantZ = -envShadowLightDir.z / envShadowLightDir.y;
}
