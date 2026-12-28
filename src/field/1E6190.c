#include "common.h"

void VecScaleDirPath(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
