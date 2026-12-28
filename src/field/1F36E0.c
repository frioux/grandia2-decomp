#include "common.h"
#pragma oldas

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;
f32 func_00214760(Vec4 *, Vec4 *);
f32 func_00214870(f32);

#define ASIN(x) (*(f32 (**)(f32))0x101908)(x)

/* The angle of a sine in degrees, rounded to the game's 16-bit angle steps. */
static inline double AsinDegrees(f32 sine) {
    return (double)(s32)((double)ASIN(sine) * 65536.0 / 6.283184) * 360.0 * (1.0 / 65536.0);
}

/* The pitch and heading, in degrees, of a unit direction. */
void FieldDirectionAngles(f32 *dir, f32 *angles) {
    Vec4 flat;
    f32 k;

    if (0.999999f < (f32)(*(s32 (**)(s32))0x101900)((s32)dir[1])) {
        angles[1] = 0.0f;
        angles[0] = 90.0f;
        return;
    }
    flat.x = dir[0];
    flat.z = dir[2];
    flat.y = 0.0f;
    flat.w = 0.0f;
    k = func_00214870(func_00214760(&flat, &flat));
    if (dir[2] < 0.0f) {
        angles[1] = AsinDegrees(-dir[0] * k);
    } else if (dir[0] < 0.0f) {
        angles[1] = 180.0 - AsinDegrees(-dir[0] * k);
    } else {
        angles[1] = -180.0 - AsinDegrees(-dir[0] * k);
    }
    angles[0] = AsinDegrees(dir[1]);
}
