#include "common.h"

void VecScale3MoveCmd(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
