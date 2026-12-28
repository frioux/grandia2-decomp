#include "common.h"

void VecScaleDirF(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
