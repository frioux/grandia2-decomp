#include "common.h"

void VecScaleLight(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
