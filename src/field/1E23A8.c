#include "common.h"

void VecScaleOcc(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
