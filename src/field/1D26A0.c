#include "common.h"

void VecScaleTenant(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
