#include "common.h"

void VecScaleState(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
