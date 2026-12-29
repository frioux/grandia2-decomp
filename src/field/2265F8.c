#include "common.h"

void VecScaleGuest(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
