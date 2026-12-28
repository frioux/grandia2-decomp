#include "common.h"
#include "slots.h"

extern s32 D_00249510;
extern s32 D_00249514;

void func_002220B0(void) {
    D_00249510 = 1;
    D_00249514 = 1;
}

void func_002220C8(void) {
    D_00249510 = 0;
}

s32 func_002220D8(void) {
    return D_00249510;
}

extern f32 D_0023B168;
extern s32 D_0023B17C;

void func_002220E8(void) {
    s32 v = func_002590B0(-D_0023B168);

    func_0025CCC0(v);
    njSetFogColor(D_0023B17C);
    D_00249514 = 1;
}
