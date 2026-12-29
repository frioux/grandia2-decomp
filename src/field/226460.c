#include "common.h"

void VecScaleDirGuest(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
