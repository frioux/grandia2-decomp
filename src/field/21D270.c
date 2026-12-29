#include "common.h"

void VecScalePartTex(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
