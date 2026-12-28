#include "common.h"

void VecScaleBattle(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
