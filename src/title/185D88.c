#include "common.h"

extern void MtxSetTranslationVec(f32 *);

void MtxTranslate(f32 x, f32 y, f32 z) {
    f32 v[4];

    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = 1.0f;
    MtxSetTranslationVec(v);
}
