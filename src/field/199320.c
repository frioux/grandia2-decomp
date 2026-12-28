#include "common.h"

void VecScaleC(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
