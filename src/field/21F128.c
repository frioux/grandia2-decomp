#include "common.h"

void VecScaleBg(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
