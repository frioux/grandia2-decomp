#include "common.h"

void VecScaleH(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
