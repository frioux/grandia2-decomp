#include "common.h"

void VecScalePath(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
