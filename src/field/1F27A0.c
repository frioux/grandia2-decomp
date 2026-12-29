#include "common.h"

void VecScale3Occs(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
