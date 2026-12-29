#include "common.h"

void FieldVecScaleXYZ(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
