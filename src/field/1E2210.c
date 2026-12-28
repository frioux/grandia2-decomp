#include "common.h"

void VecScaleDirEvt(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
