#include "common.h"

void VecScale3EvtArea(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
