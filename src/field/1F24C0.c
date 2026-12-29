#include "common.h"

void VecScaleDirOccs(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
