#include "common.h"

void VecScaleDirWall(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
