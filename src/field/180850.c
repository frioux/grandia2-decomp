#include "common.h"

void VecScale3D(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
