#include "common.h"

void VecScaleDirMapLoad(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
