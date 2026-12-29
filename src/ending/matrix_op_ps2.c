/*
 * The matrix functions this program adds to the Ninja library's, working on the
 * top of its matrix stack, and a few maths helpers. Several are stubs that
 * print their own name.
 */
#include "common.h"
#include "slots.h"
#include "sys_vars.h"

extern char gMtxTransScaleMessage[]; /* the stubs' messages */
extern char gMtxScaleMessage[];
extern char gMtxPushMatrixMessage[];

void MtxSetTranslationVec(f32 *in);
void MtxRotateXYZ(s32 x, s32 y, s32 z);
void MtxTransScale(f32 x, f32 y, f32 z);

/* multiplies a point by the matrix; `full` includes the point's w and writes the result */
void MtxTransform(f32 *in, f32 *out, s32 full) {
    f32 v[4];
    f32 *m = njMatrixTop;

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
    f32 *dst = njMatrixTop;
    s32 i;

    for (i = 0; i < 16; i++) {
        *dst++ = *src++;
    }
}

/* Transforms a point by the current matrix into its translation row (VU0). */
void MtxSetTranslationVec(f32 *in) {
    f32 v[4];
    f32 *m = njMatrixTop;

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

/* multiplies by a rotation of the three angles */
void MtxRotateXYZ(s32 x, s32 y, s32 z) {
    f32 m[16];
    f32 unused[16];
    f32 sx = njSin(x);
    f32 cx = njCos(x);
    f32 sy = njSin(y);
    f32 cy = njCos(y);
    f32 sz = njSin(z);
    f32 cz = njCos(z);

    m[0] = cy * cz;
    m[1] = cy * sz;
    m[2] = -sy;
    m[3] = 0.0f;
    m[4] = -(cx * sz) + sx * sy * cz;
    m[5] = cx * cz + sx * sy * sz;
    m[6] = sx * cy;
    m[7] = 0.0f;
    m[8] = sx * sz + cx * sy * cz;
    m[9] = -(sx * cz) + cx * sy * sz;
    m[10] = cx * cy;
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 1.0f;
    njMultiMatrix(0, m);
}

void MtxTransScale(f32 x, f32 y, f32 z) {
    scePrintf(gMtxTransScaleMessage);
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

void MtxRotateVec(s32 *angles) {
    MtxRotateXYZ(angles[0], angles[1], angles[2]);
}

/* rotates by the three angles */
void MtxRotate(s32 x, s32 y, s32 z) {
    MtxRotateXYZ(x, y, z);
}

void MtxScaleV(f32 *scale) {
    njScaleV(scale);
}

void MtxScale(f32 x, f32 y, f32 z) {
    scePrintf(gMtxScaleMessage);
    MtxTransScale(x, y, z);
}

void MtxPushMatrix(void) {
    scePrintf(gMtxPushMatrixMessage);
}

/* the dot product of two four-component vectors */
f32 VuVecDot(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
}

/* `angle` in the library's units, 65536 to a turn; computed in double here */
void MtxSinCos(s32 angle, f32 *sine, f32 *cosine) {
    *sine = sinf((f32)((double)angle * 6.283184 * (1.0 / 65536.0)));
    *cosine = cosf((f32)((double)angle * 6.283184 * (1.0 / 65536.0)));
}

f32 InvSqrt(f32 x) {
    return 1.0f / sqrtf(x);
}

/* MtxTransform with the point's w */
void MtxTransformFull(f32 *in, f32 *out) {
    MtxTransform(in, out, 1);
}

/* empty */
void EndingMtxApplyStub(void) {
}

/* empty */
void EndingMtxStub(void) {
}
