#include "common.h"

typedef struct {
    f32 x, y, z;
} V3;
extern V3 D_002E75F0[];

void func_0025DF40(s32 index, f32 x, f32 y, f32 z) {
    D_002E75F0[index - 2].x = x;
    D_002E75F0[index - 2].y = y;
    D_002E75F0[index - 2].z = z;
}
