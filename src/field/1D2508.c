#include "common.h"

void VecScaleDirTenant(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
