#include "common.h"

void VecScale3Col(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
