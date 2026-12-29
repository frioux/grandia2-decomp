#include "common.h"

void VecScaleColl(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
