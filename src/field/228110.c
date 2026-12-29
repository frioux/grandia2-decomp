#include "common.h"

void VecScaleDirParticle(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
