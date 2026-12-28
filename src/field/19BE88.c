#include "common.h"

void VecScaleI(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
