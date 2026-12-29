#include "common.h"

void VecScaleTrail(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
