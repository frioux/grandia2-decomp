#include "common.h"

void FieldVecScale3(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
