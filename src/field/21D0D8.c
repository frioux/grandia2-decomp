#include "common.h"

void VecScaleDirPartTex(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
