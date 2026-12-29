#include "common.h"

void VecScaleDirDbgDraw(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
