#include "common.h"

void VecScaleMiniGameDraw(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
