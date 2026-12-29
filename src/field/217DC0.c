#include "common.h"

void VecScaleDirLight(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
