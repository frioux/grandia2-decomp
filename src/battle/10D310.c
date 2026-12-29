#include "common.h"

extern f32 MtxDot4(f32 *, f32 *);
extern f32 InvSqrt(f32);

/* Makes a vector one long. */
void UtilVecNormalize(f32 *v) {
    f32 scale = InvSqrt(MtxDot4(v, v));

    *v++ *= scale;
    *v++ *= scale;
    *v *= scale;
}
