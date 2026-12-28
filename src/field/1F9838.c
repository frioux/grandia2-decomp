#include "common.h"

void VecScaleMain(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
