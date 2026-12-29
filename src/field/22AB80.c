#include "common.h"

void VecScaleMiniGame(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
