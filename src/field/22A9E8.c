#include "common.h"

void VecScaleDirMiniGame(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
