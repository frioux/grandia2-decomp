#include "common.h"

void VecScaleCond(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
