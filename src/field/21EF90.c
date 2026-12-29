#include "common.h"

void VecScaleDirBg(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
