#include "common.h"

void VecScaleDirWeather(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
