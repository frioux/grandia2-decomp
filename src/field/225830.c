#include "common.h"

void VecScale3Weather(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
