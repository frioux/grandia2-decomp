#include "common.h"

void VecScaleDirCam(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
