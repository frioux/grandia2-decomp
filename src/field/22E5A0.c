#include "common.h"

void VecScale3MiniGameDraw(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
