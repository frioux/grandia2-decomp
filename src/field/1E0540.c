#include "common.h"

void VecScaleDirEvtArea(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
