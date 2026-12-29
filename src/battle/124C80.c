#include "common.h"
#include "slots.h"
#pragma cc 991111-01

typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    u8 pad0[0x2C];
    f32 level;              /* +0x2C */
} View00124C80;

typedef struct {
    f32 corner[4];          /* filled in for each disc */
    f32 uv[4];
} Quad00124C80;

extern f32 btlFlareStrength;
extern View00124C80 envStageParam;
extern Vec3f btlLightSunPosition;
extern u8 btlFlareTexList[];
extern void UtilWorldToScreen(s32, Vec3f *, f32 *);
extern void EnvFlareDrawSprite(s32, f32 *, f32, f32, f32);


/* Draws the lens flare toward the lamp, fading with its distance from the middle. */
void EnvFlareDraw(void) {
    f32 screen[4];
    Quad00124C80 quad;
    f32 alpha;
    f32 scale;

    if (btlFlareStrength <= 0.0f || envStageParam.level <= 0.0f) {
        return;
    }
    UtilWorldToScreen(0, &btlLightSunPosition, screen);
    scale = njSqrt((screen[0] - 320.0f) * (screen[0] - 320.0f) + (screen[1] - 240.0f) * (screen[1] - 240.0f)) / 200.0f;
    if (screen[0] < 0.0f) {
        screen[0] = 0.0f - screen[0];
    } else if (640.0f < screen[0]) {
        screen[0] = screen[0] - 640.0f;
    } else {
        screen[0] = 0.0f;
    }
    if (screen[1] < 0.0f) {
        screen[1] = 0.0f - screen[1];
    } else if (480.0f < screen[1]) {
        screen[1] = screen[1] - 480.0f;
    } else {
        screen[1] = 0.0f;
    }
    if (screen[1] > screen[0]) {
        screen[0] = screen[1];
    }
    if (256.0f < screen[0]) {
        alpha = 0.0f;
    } else {
        alpha = (256.0f - screen[0]) * 0.00390625f * envStageParam.level * btlFlareStrength;
    }
    if (0.0f < alpha) {
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
        (*(void (**)(u8 *))njSetTextureSlot)(btlFlareTexList);
        njQuadTextureStart(1);
        quad.uv[0] = quad.uv[1] = 0.0f;
        quad.uv[2] = quad.uv[3] = 0.99609375f;
        EnvFlareDrawSprite(0, quad.corner, alpha * 0.52f, 1.0f, 320.0f);
        EnvFlareDrawSprite(1, quad.corner, alpha * 0.48f, scale * 0.25f, 32.0f);
        EnvFlareDrawSprite(2, quad.corner, alpha * 0.44f, scale * 0.15f, 28.0f);
        EnvFlareDrawSprite(3, quad.corner, alpha * 0.4f, scale * 0.075f, 12.0f);
        EnvFlareDrawSprite(4, quad.corner, alpha * 0.36f, scale * 0.003f, 56.0f);
        EnvFlareDrawSprite(5, quad.corner, alpha * 0.32f, scale * -0.002f, 24.0f);
        EnvFlareDrawSprite(6, quad.corner, alpha * 0.28f, scale * -0.015f, 64.0f);
        EnvFlareDrawSprite(7, quad.corner, alpha * 0.24f, scale * -0.025f, 112.0f);
        njQuadTextureEnd();
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
    }
}
