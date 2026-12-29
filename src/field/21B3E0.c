#include "common.h"

void VecScaleShadow(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
