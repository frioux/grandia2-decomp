#include "common.h"

void VecScale3Occ(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
