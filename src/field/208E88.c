#include "common.h"

void VecScaleDirMdlPool(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
