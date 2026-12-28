/* Parked: score 110. The disc has one more nop between the first screen compare and its branch. */
#include "common.h"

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

extern f32 D_00161AAC;
extern View00124C80 D_001655E8;
extern Vec3f D_00164B80;
extern u8 D_00161AB8[];
extern void func_0010E080(s32, Vec3f *, f32 *);
extern void func_00124B28(s32, f32 *, f32, f32, f32);

#define SQRT (*(f32 (**)(f32))0x100A4C)
#define BLEND (*(void (**)(s32, s32))0x100588)

/* Draws the lens flare toward the lamp, fading with its distance from the middle. */
void func_00124C80(void) {
    f32 screen[4];
    Quad00124C80 quad;
    f32 alpha;
    f32 scale;

    if (D_00161AAC <= 0.0f || D_001655E8.level <= 0.0f) {
        return;
    }
    func_0010E080(0, &D_00164B80, screen);
//{
    scale = SQRT((screen[0] - 320.0f) * (screen[0] - 320.0f) + (screen[1] - 240.0f) * (screen[1] - 240.0f)) / 200.0f;
//|
    scale = SQRT((screen[0] - 320.0f) * (screen[0] - 320.0f) + (screen[1] - 240.0f) * (screen[1] - 240.0f));
    scale /= 200.0f;
//|
    {
        f32 away = SQRT((screen[0] - 320.0f) * (screen[0] - 320.0f) + (screen[1] - 240.0f) * (screen[1] - 240.0f));

        scale = away / 200.0f;
    }
//}
//{
    if (screen[0] < 0.0f) {
//|
    if (0.0f > screen[0]) {
//}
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
        alpha = (256.0f - screen[0]) * 0.00390625f * D_001655E8.level * D_00161AAC;
    }
    if (0.0f < alpha) {
        BLEND(0, 8);
        BLEND(1, 10);
        (*(void (**)(u8 *))0x100A14)(D_00161AB8);
        (*(void (**)(s32))0x100884)(1);
        quad.uv[0] = quad.uv[1] = 0.0f;
        quad.uv[2] = quad.uv[3] = 0.99609375f;
        func_00124B28(0, quad.corner, alpha * 0.52f, 1.0f, 320.0f);
        func_00124B28(1, quad.corner, alpha * 0.48f, scale * 0.25f, 32.0f);
        func_00124B28(2, quad.corner, alpha * 0.44f, scale * 0.15f, 28.0f);
        func_00124B28(3, quad.corner, alpha * 0.4f, scale * 0.075f, 12.0f);
        func_00124B28(4, quad.corner, alpha * 0.36f, scale * 0.003f, 56.0f);
        func_00124B28(5, quad.corner, alpha * 0.32f, scale * -0.002f, 24.0f);
        func_00124B28(6, quad.corner, alpha * 0.28f, scale * -0.015f, 64.0f);
        func_00124B28(7, quad.corner, alpha * 0.24f, scale * -0.025f, 112.0f);
        (*(void (**)(void))0x100880)();
        BLEND(0, 8);
        BLEND(1, 6);
    }
}
