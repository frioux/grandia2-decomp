#include "common.h"

void VecScaleDirClip(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
