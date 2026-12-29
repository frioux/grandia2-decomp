#include "common.h"

void VecScaleE(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
