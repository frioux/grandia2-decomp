#include "common.h"

void VecScaleDirBattle(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
