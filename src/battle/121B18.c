#include "common.h"

typedef struct {
    f32 x, y, z, w;
    u8 pad10[0x1C];
} Unk164BAC;

extern f32 btlLightSun[];
extern Unk164BAC btlPointLightColours[];

void EnvLightSetColor(s32 i, f32 x, f32 y, f32 z, f32 w) {
    f32 *v;

    if (i >= 0) {
        if (i < 0x10) {
            v = &btlPointLightColours[i].x;
        } else {
            v = btlLightSun;
        }
        *v++ = x;
        *v++ = y;
        *v++ = z;
        *v = w;
    }
}
