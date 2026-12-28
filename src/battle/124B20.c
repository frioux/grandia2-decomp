#include "common.h"
#include "battle.h"
#include "slots.h"

void func_00124B20(void) {
}

typedef struct {
    u8 pad0[0x30];
    Vec3f place;
} Light00124B28;

extern Light00124B28 D_00164B50;
extern void UtilWorldToScreen(s32, Vec3f *, f32 *);

/* Sets up one sprite of the flare of the light: a square of half side `size`
 * on the screen, `step` of the way from the view's target to the light. */
void EnvFlareDrawSprite(s32 index, f32 *quad, f32 alpha, f32 step, f32 size) {
    Vec3f place;
    f32 screen[4];

    (*(void (**)(s32, s32))njSetQuadTextureSlot)(index + 1, ((s32)(alpha * 255.0f) << 24) | 0xFFFFFF);
    place.x = btlCameraShot.target.x + (D_00164B50.place.x - btlCameraShot.target.x) * step;
    place.y = btlCameraShot.target.y + (D_00164B50.place.y - btlCameraShot.target.y) * step;
    place.z = btlCameraShot.target.z + (D_00164B50.place.z - btlCameraShot.target.z) * step;
    UtilWorldToScreen(0, &place, screen);
    quad[0] = screen[0] - size;
    quad[2] = screen[0] + size;
    quad[1] = screen[1] - size;
    quad[3] = screen[1] + size;
    (*(void (**)(f32 *, f32))njDrawQuadTextureSlot)(quad, -1.0f / (index * 0.01f + -3.2f));
}
