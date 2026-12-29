#include "common.h"

void VecScale3State(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
