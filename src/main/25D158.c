#include "common.h"

extern s32 D_002E7510;
extern f32 D_002E6B08[];
extern void func_0026D240(void);

void func_0025D158(s32 value) {
    D_002E7510 = value;
}

void func_0025D168(f32 *src) {
    D_002E6B08[0] = src[0];
    D_002E6B08[3] = src[3];
    D_002E6B08[4] = src[4];
    func_0026D240();
}

void func_0025D190(f32 a) {
    D_002E6B08[0] = a;
    func_0026D240();
}
