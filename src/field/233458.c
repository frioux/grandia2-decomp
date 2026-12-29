#include "common.h"

void VecScaleDirTex(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
