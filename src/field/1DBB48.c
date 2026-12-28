#include "common.h"

void VecScaleCol(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
