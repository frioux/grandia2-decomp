#include "common.h"

void VecScaleDirCol(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
