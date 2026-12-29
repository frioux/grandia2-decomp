#include "common.h"

void VecScaleWeather(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
