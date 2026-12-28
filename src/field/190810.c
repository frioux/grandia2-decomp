#include "common.h"

void VecScaleDirH(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
