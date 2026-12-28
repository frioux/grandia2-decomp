#include "common.h"

void VecScaleDirCond(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
