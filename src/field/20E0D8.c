#include "common.h"

void VecScaleDirObjRes(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
