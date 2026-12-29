#include "common.h"

void VecScaleOccs(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
