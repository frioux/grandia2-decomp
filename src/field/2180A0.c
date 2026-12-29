#include "common.h"

void VecScale3Light(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
