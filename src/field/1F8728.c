#include "common.h"

void VecScaleCmd(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
