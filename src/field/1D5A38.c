#include "common.h"

void VecScaleTenantAi(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
