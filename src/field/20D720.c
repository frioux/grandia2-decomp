#include "common.h"

void VecScaleFldObj(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
