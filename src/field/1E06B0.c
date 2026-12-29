#include "common.h"

void VecSwapXWEvtArea(f32 *v) {
    f32 x = (s32)v[0];

    v[0] = -v[3];
    v[3] = x;
}
