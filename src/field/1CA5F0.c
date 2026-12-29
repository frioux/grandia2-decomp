#include "common.h"

void VecScalePartyModel(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
