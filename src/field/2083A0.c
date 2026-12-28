#include "common.h"

void FieldVecScale(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
