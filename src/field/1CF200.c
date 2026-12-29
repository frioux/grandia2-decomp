#include "common.h"

void VecScale3Trail(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
