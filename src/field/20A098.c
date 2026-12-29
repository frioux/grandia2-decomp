#include "common.h"

void VecScaleDirParty(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
