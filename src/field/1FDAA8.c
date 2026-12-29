#include "common.h"

void VecScaleMapLoad(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
