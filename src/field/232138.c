#include "common.h"
#include "slots.h"

extern void MemZeroDbgDraw(u32, s32);

void func_00232138(void) {
    MemZeroDbgDraw(0x8CFFF000, 0x10);
}

extern u8 gPartOffsetMatrix[];
extern void ChrModelGetPartXform(s32 *, s32, s32, s32);

void ChrModelGetPartOffset(s32 *arg0, s32 arg1, s32 arg2) {
    ChrModelGetPartXform(arg0, 0, arg1, arg2);
    (*(void (**)(u8 *))njUnitMatrixSlot)(gPartOffsetMatrix);
    (*(void (**)(u8 *, s32, s32, s32))njRotateXYZSlot)(gPartOffsetMatrix, arg0[5], arg0[6], arg0[7]);
    (*(void (**)(u8 *, s32, s32))njCalcPointSlot)(gPartOffsetMatrix, arg2, arg2);
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S2321D8;

extern f32 VuVecDot(f32 *, f32 *);
extern f32 InvSqrt(f32);

void VecToAngles(S2321D8 *dir, s32 *pitch, s32 *yaw) {
    f32 v[4];
    f32 x = dir->x;
    f32 y = dir->y;
    f32 z = dir->z;
    f32 length;

    if ((f32)abs((s32)y) > 0.999999f) {
        *pitch = 0x4000;
        *yaw = 0;
        return;
    }
    v[0] = x;
    v[1] = 0.0f;
    v[2] = z;
    v[3] = 0.0f;
    length = InvSqrt(VuVecDot(v, v));
    if (z < 0.0f) {
        *yaw = (asinf(-x * length) * 65536.0) / 6.283184;
    } else if (x < 0.0f) {
        *yaw = 0x8000 - (s32)((asinf(-x * length) * 65536.0) / 6.283184);
    } else {
        *yaw = -0x8000 - (s32)((asinf(-x * length) * 65536.0) / 6.283184);
    }
    *pitch = (asinf(y) * 65536.0) / 6.283184;
}

void VecToAnglesDbgDraw(S2321D8 *dir, s32 *pitch, s32 *yaw) {
    f32 v[4];
    f32 x = dir->x;
    f32 y = dir->y;
    f32 z = dir->z;
    f32 length;

    if ((f32)abs((s32)y) > 0.999999f) {
        *pitch = 0x4000;
        *yaw = 0;
        return;
    }
    v[0] = x;
    v[1] = 0.0f;
    v[2] = z;
    v[3] = 0.0f;
    length = InvSqrt(VuVecDot(v, v));
    if (z < 0.0f) {
        *yaw = (asinf(-x * length) * 65536.0) / 6.283184;
    } else if (x < 0.0f) {
        *yaw = 0x8000 - (s32)((asinf(-x * length) * 65536.0) / 6.283184);
    } else {
        *yaw = -0x8000 - (s32)((asinf(-x * length) * 65536.0) / 6.283184);
    }
    *pitch = (asinf(y) * 65536.0) / 6.283184;
}

void VecToAnglesXYZ(f32 x, f32 y, f32 z, s32 *pitch, s32 *yaw) {
    f32 length;
    f32 unused[4];

    if (__builtin_fabsf(y) > 0.999999f) {
        *pitch = 0x4000;
        *yaw = 0;
        return;
    }
    length = InvSqrt(x * x + z * z);
    if (z < 0.0f) {
        *yaw = (asinf(-x * length) * 65536.0) / 6.283184;
    } else if (x < 0.0f) {
        *yaw = 0x8000 - (s32)((asinf(-x * length) * 65536.0) / 6.283184);
    } else {
        *yaw = -0x8000 - (s32)((asinf(-x * length) * 65536.0) / 6.283184);
    }
    *pitch = (asinf(y) * 65536.0) / 6.283184;
}
