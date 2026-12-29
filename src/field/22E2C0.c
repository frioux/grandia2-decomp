#include "common.h"

void VecScaleDirMiniGameDraw(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
