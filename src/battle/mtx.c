/* The battle's own copy of the matrix and vector routines. */
#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

/* what the routines that do nothing print */
extern s32 btlMtxTransScaleMessage;
extern s32 btlMtxScaleMessage;
extern s32 btlMtxPushMatrixMessage;

void MtxTransform(f32 *in, f32 *out, s32 full) {
    f32 v[4];
    f32 *m = **(f32 ***)0x10200C;

    if (full != 0) {
        v[0] = in[0] * m[0] + in[1] * m[4] + in[2] * m[8] + in[3] * m[12];
        v[1] = in[0] * m[1] + in[1] * m[5] + in[2] * m[9] + in[3] * m[13];
        v[2] = in[0] * m[2] + in[1] * m[6] + in[2] * m[10] + in[3] * m[14];
        v[3] = in[0] * m[3] + in[1] * m[7] + in[2] * m[11] + in[3] * m[15];
        out[0] = v[0];
        out[1] = v[1];
        out[2] = v[2];
        out[3] = v[3];
    } else {
        v[0] = in[0] * m[0] + in[1] * m[4] + in[2] * m[8] + m[12];
        v[1] = in[0] * m[1] + in[1] * m[5] + in[2] * m[9] + m[13];
        v[2] = in[0] * m[2] + in[1] * m[6] + in[2] * m[10] + m[14];
    }
}

void MtxTransformInPlace(f32 *v) {
    MtxTransform(v, v, 0);
}

void MtxLoad(f32 *src) {
    f32 *dst = **(f32 ***)0x10200C;
    s32 i;

    for (i = 0; i < 16; i++) {
        *dst++ = *src++;
    }
}

/* Transforms a point by the current matrix into its translation row (VU0). */
void MtxSetTranslationVec(f32 *in) {
    f32 v[4];
    f32 *m = **(f32 ***)0x10200C;

    v[0] = in[0];
    v[1] = in[1];
    v[2] = in[2];
    v[3] = 0.0f;
    asm volatile("lqc2 $vf1, 0x0(%0)\n\t"
                 "lqc2 $vf4, 0x0(%1)\n\t"
                 "lqc2 $vf5, 0x10(%1)\n\t"
                 "lqc2 $vf6, 0x20(%1)\n\t"
                 "lqc2 $vf7, 0x30(%1)\n\t"
                 "vmulax.xyzw ACC, $vf4, $vf1x\n\t"
                 "vmadday.xyzw ACC, $vf5, $vf1y\n\t"
                 "vmaddaz.xyzw ACC, $vf6, $vf1z\n\t"
                 "vmaddw.xyzw $vf2, $vf7, $vf0w\n\t"
                 "sqc2 $vf2, 0x30(%1)" : : "r"(v), "r"(m) : "memory");
}

/* builds the rotation and multiplies the current matrix by it */
void MtxRotateXYZ(s32 x, s32 y, s32 z) {
    f32 m[16];
    f32 unused[16];
    f32 c1 = njSin(x);
    f32 s1 = njCos(x);
    f32 c2 = njSin(y);
    f32 s2 = njCos(y);
    f32 c3 = njSin(z);
    f32 s3 = njCos(z);

    m[0] = s2 * s3;
    m[1] = s2 * c3;
    m[2] = -c2;
    m[3] = 0.0f;
    m[4] = -(s1 * c3) + c1 * c2 * s3;
    m[5] = s1 * s3 + c1 * c2 * c3;
    m[6] = c1 * s2;
    m[7] = 0.0f;
    m[8] = c1 * c3 + s1 * c2 * s3;
    m[9] = -(c1 * s3) + s1 * c2 * c3;
    m[10] = s1 * s2;
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 1.0f;
    njMultiMatrix(0, m);
}

void MtxTransScale(f32 x, f32 y, f32 z) {
    scePrintf(&btlMtxTransScaleMessage);
}

void MtxTranslateVec(f32 *v) {
    MtxSetTranslationVec(v);
}

void MtxTranslate(f32 x, f32 y, f32 z) {
    f32 v[4];

    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = 1.0f;
    MtxSetTranslationVec(v);
}

void MtxRotateVec(s32 *args) {
    MtxRotateXYZ(args[0], args[1], args[2]);
}

void MtxRotateXYZForward(s32 x, s32 y, s32 z) {
    MtxRotateXYZ(x, y, z);
}

void MtxScaleV(f32 *scale) {
    njScaleV(scale);
}

void MtxScale(f32 x, f32 y, f32 z) {
    scePrintf(&btlMtxScaleMessage);
    MtxTransScale(x, y, z);
}

void MtxPushMatrix(void) {
    scePrintf(&btlMtxPushMatrixMessage);
}

f32 MtxDot4(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
}

/* The constant goes to .rodata (0x1830D8). */
void MtxSinCos(s32 angle, f32 *s, f32 *c) {
    *s = sinf((f32)((double)angle * 6.283184 * (1.0 / 65536.0)));
    *c = cosf((f32)((double)angle * 6.283184 * (1.0 / 65536.0)));
}

/* the reciprocal of what the slot at 0x101994 returns */
f32 InvSqrt(void) {
    return 1.0f / (*(f32 (**)(void))sqrtfSlot)();
}

void MtxTransformFull(f32 *in, f32 *out) {
    MtxTransform(in, out, 1);
}

void BtlMtxApplyStub(void) {
}

void BtlMtxStub(void) {
}
