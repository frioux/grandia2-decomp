#include "common.h"

/* Transforms a point by the current matrix into its translation row (VU0). */

#define mA (*(f32 (**)(s32))0x100A44)
#define mB (*(f32 (**)(s32))0x100598)

/* Transforms a point by the current matrix into its translation row (VU0). */

#define mA (*(f32 (**)(s32))0x100A44)
#define mB (*(f32 (**)(s32))0x100598)

void FieldMatrixRotate(s32 x, s32 y, s32 z) {
    f32 m[16];
    f32 unused[16];
    f32 c1 = mA(x);
    f32 s1 = mB(x);
    f32 c2 = mA(y);
    f32 s2 = mB(y);
    f32 c3 = mA(z);
    f32 s3 = mB(z);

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
    (*(void (**)(s32, f32 *))0x1007E8)(0, m);
}
