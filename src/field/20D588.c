#include "common.h"

void VecScaleDirFldObj(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
