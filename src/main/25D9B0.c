#include "common.h"

extern s16 D_002E7504, D_002E7506, D_002E7508, D_002E750A;

void njUserClipping(s32 on, f32 *r) {
    if (on == 0) {
        D_002E7504 = 0;
        D_002E7508 = 0;
        D_002E7506 = 0x280;
        D_002E750A = 0x1E0;
    } else {
        D_002E7504 = r[0] * 32.0f;
        D_002E7508 = r[1] * 32.0f;
        D_002E7506 = r[2] * 32.0f + 31.0f;
        D_002E750A = r[3] * 32.0f + 31.0f;
    }
}
