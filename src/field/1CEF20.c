#include "common.h"

void VecScaleDirTrail(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
