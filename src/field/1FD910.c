#include "common.h"

void VecScaleDirMap(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
