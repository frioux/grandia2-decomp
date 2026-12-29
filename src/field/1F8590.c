#include "common.h"

void VecScaleDirMain(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
