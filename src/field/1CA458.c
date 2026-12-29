#include "common.h"

void VecScaleDirPartyModel(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
