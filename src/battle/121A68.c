#include "common.h"

typedef struct {
    f32 x, y, z;
    u8 padC[0x20];
} Unk164BA0;

extern f32 btlLightSunPosition[];
extern Unk164BA0 btlPointLightPositions[];

void EnvLightSetPosition(s32 i, f32 x, f32 y, f32 z) {
    f32 *v;

    if (i >= 0) {
        if (i < 0x10) {
            v = &btlPointLightPositions[i].x;
        } else {
            v = btlLightSunPosition;
        }
        *v++ = x;
        *v++ = y;
        *v = z;
    }
}
