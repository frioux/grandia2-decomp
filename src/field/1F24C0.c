#include "common.h"

void VecScaleDirOcc(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
