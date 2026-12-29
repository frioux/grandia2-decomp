/* Small angle and vector maths: turning about Y, yaw towards a point, rotation and direction. */
#pragma cc 991111-01
#pragma oldas
#include "common.h"
#include "slots.h"

#define ASIN(x) asinf(x)

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vector;

f32 VuVecDot(Vec4 *, Vec4 *);
f32 InvSqrt(f32);

void VecRotateY(void *arg0, s32 arg1) {
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f21_2;

    temp_f21 = njCos(arg1);
    temp_f21_2 = (temp_f21 * (*(f32 *)((u8 *)(arg0) + 0))) - (njSin(arg1) * (*(f32 *)((u8 *)(arg0) + 8)));
    temp_f20 = njSin(arg1);
    temp_f0 = njCos(arg1);
    temp_f20_2 = temp_f20 * (*(f32 *)((u8 *)(arg0) + 0));
    (*(f32 *)((u8 *)(arg0) + 0)) = temp_f21_2;
    (*(f32 *)((u8 *)(arg0) + 8)) = (f32) -(temp_f20_2 + (temp_f0 * (*(f32 *)((u8 *)(arg0) + 8))));
}

/* The heading in degrees from one place to another. */
f32 FldCalcYaw(f32 *to, f32 *from) {
    f32 x = to[0] - from[0];
    f32 z = to[2] - from[2];
    f32 r = acosf(x / njSqrt(x * x + z * z));
    f32 a = (double)r * 180.0 / 3.141592;

    if (from[2] > to[2]) {
        a -= 90.0f;
        if (a < 0.0f) {
            a += 360.0f;
        }
    } else {
        a = 270.0f - a;
    }
    return a;
}

/* The angle of a sine in degrees, rounded to the game's 16-bit angle steps. */
static inline double AsinDegrees(f32 sine) {
    return (double)(s32)((double)ASIN(sine) * 65536.0 / 6.283184) * 360.0 * (1.0 / 65536.0);
}

/* The pitch and heading, in degrees, of a unit direction. */
void OccRotToVecStub(f32 *dir, f32 *angles) {
    Vec4 flat;
    f32 k;

    if (0.999999f < (f32)abs((s32)dir[1])) {
        angles[1] = 0.0f;
        angles[0] = 90.0f;
        return;
    }
    flat.x = dir[0];
    flat.z = dir[2];
    flat.y = 0.0f;
    flat.w = 0.0f;
    k = InvSqrt(VuVecDot(&flat, &flat));
    if (dir[2] < 0.0f) {
        angles[1] = AsinDegrees(-dir[0] * k);
    } else if (dir[0] < 0.0f) {
        angles[1] = 180.0 - AsinDegrees(-dir[0] * k);
    } else {
        angles[1] = -180.0 - AsinDegrees(-dir[0] * k);
    }
    angles[0] = AsinDegrees(dir[1]);
}

/* the unit vector of the angles (in degrees) `angles->x` and `angles->y` */
void OccVecToRotStub(Vector *angles, Vector *out) {
    s32 yaw = (s32) (angles->x * 65536.0 / 360.0);
    s32 pitch = (s32) (angles->y * 65536.0 / 360.0);
    f32 a = njSin(pitch);
    f32 x = a * njCos(yaw);
    f32 b = njCos(pitch);
    f32 z = b * njCos(yaw);
    f32 y = njTan(yaw);
    f32 length = sqrtf(x * x + z * z);

    out->z = z;
    out->x = x;
    out->y = -y * length;
}
