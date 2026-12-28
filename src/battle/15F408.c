#include "common.h"

extern void MtxTransform(f32 *, f32 *, s32);

void MtxTransformInPlace(f32 *v) {
    MtxTransform(v, v, 0);
}
