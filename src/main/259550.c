#include "common.h"

extern s32 njMatrixStackSize;
extern s32 njMatrixStackDepth;
extern s32 njVectorNormalize;
extern f32 *njMatrixStack;
extern f32 *njCurrentMatrix;

void njInitMatrix(f32 *m, s32 a, s32 b) {
    njMatrixStackSize = a;
    njMatrixStackDepth = 1;
    njMatrixStack = m;
    njCurrentMatrix = m;
    njVectorNormalize = b;
    m[0] = -m[0];
    m[5] = -m[5];
}
