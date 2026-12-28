#include "common.h"

extern void MtxTransform(f32 *, f32 *, s32);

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
