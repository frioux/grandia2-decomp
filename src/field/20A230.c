#include "common.h"

void VecScaleParty(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
