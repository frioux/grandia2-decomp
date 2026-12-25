#include "common.h"

extern s32 D_002E6CCC;
extern s32 D_002E6CD0;
extern s32 D_002E6BD4;
extern f32 *D_002E6BA4;
extern f32 *D_002E6BA0;

void func_00259550(f32 *m, s32 a, s32 b) {
    D_002E6CCC = a;
    D_002E6CD0 = 1;
    D_002E6BA4 = m;
    D_002E6BA0 = m;
    D_002E6BD4 = b;
    m[0] = -m[0];
    m[5] = -m[5];
}
