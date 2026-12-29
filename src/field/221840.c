#include "common.h"

void VecScaleDirFog(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
