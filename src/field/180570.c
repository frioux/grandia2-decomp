#include "common.h"

void VecScaleDirD(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
