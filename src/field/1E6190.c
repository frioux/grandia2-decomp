#include "common.h"

void VecScaleDirOccOp(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
