#include "common.h"

void VecScale3OccOp(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
