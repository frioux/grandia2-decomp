#include "common.h"

void VecScaleEvtArea(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
