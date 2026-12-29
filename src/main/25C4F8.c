#include "common.h"

extern void njScale(s32, f32, f32, f32);

void njScaleV(f32 *v) {
    njScale(0, v[0], v[1], v[2]);
}
