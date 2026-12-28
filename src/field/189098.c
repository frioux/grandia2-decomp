#include "common.h"

void VecScaleDirG(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
