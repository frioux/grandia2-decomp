#include "common.h"

extern s32 njMatrixStackSize;
extern s32 njMatrixStackDepth;
extern s32 D_002E6BD4;
extern f32 *D_002E6BA4;
extern f32 *njCurrentMatrix;

void njInitMatrix(f32 *m, s32 a, s32 b) {
    njMatrixStackSize = a;
    njMatrixStackDepth = 1;
    D_002E6BA4 = m;
    njCurrentMatrix = m;
    D_002E6BD4 = b;
    m[0] = -m[0];
    m[5] = -m[5];
}
