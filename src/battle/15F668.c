#include "common.h"
#include "battle.h"

extern void MtxSetTranslationVec(f32 *);
extern void MtxRotateXYZ(s32, s32, s32);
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
