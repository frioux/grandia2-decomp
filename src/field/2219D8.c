#include "common.h"

void VecScaleFog(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
