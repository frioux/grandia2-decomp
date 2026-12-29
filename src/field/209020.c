#include "common.h"

void VecScaleMdlPool(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
