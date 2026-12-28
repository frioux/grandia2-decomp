#include "common.h"

void VecScaleG(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
