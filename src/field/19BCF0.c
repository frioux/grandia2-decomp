#include "common.h"

void VecScaleDirI(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
