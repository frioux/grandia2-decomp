#include "common.h"

void VecScaleDirDraw(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
