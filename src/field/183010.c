#include "common.h"

void VecScaleDirE(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
