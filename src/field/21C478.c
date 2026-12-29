#include "common.h"

void VecScaleClip(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
