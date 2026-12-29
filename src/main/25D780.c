#include "common.h"

extern void njTranslate(s32, f32, f32, f32);

void njTranslateV(f32 *v) {
    njTranslate(0, v[0], v[1], v[2]);
}
