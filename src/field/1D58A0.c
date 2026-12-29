#include "common.h"

void VecScaleDirTenantAi(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
