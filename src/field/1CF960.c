#include "common.h"

void VecScaleDirArea(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
