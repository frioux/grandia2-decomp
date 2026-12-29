#include "common.h"
#include "slots.h"

/* Transforms a point by the current matrix into its translation row (VU0). */


/* Transforms a point by the current matrix into its translation row (VU0). */


void FieldMatrixRotate(s32 x, s32 y, s32 z) {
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
