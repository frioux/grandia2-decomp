#include "common.h"

void VecScaleEvt(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
