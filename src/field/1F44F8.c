#include "common.h"

void VecScaleMoveCmd(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
