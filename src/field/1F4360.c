#include "common.h"

void VecScaleDirMoveCmd(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
