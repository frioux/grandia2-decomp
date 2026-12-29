#include "common.h"
#include "slots.h"

extern s32 btlPointLightRanges;

void EnvLightSetRange(s32 arg0, f32 fparg0, f32 fparg1) {
    void *temp_v1;
    if (arg0 >= 0) {
        temp_v1 = (s32 *) ((arg0 * 0x2C) + ((u8 *) (&btlPointLightRanges)));
        *((f32 *) (((u8 *) temp_v1) + 0)) = fparg0;
        *((f32 *) (((u8 *) temp_v1) + 4)) = fparg1;
    }
}

typedef struct {
    f32 scale;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 x, y, z;
} View121B90;

extern View121B90 btlLight;
extern f32 envDimCur;
extern u8 btlLightDirection[];

/* Sets the view up for drawing, wider or not by mode. */
void DrawViewSet(s32 mode) {
    f32 out[3];

    njCnkSetEasyLightColor(btlLight.x, btlLight.y, btlLight.z);
    if (mode == 1) {
        njCnkSetEasyLightIntensity(btlLight.unk10 * btlLight.scale, btlLight.unk8);
    } else {
        njCnkSetEasyLightIntensity(btlLight.unk10 * btlLight.scale * envDimCur, btlLight.unk8);
    }
    njCalcVector(0, btlLightDirection, out);
    njCnkSetEasyLight(out[0], out[1], out[2]);
}

/* DrawViewSet with the second value taken part of the way to two minus itself. */
void DrawViewSetBlend(s32 mode, f32 t) {
    f32 out[3];
    f32 second;

    njCnkSetEasyLightColor(btlLight.x, btlLight.y, btlLight.z);
    second = (2.0f - btlLight.unk8) * t + btlLight.unk8;
    if (mode == 1) {
        njCnkSetEasyLightIntensity(btlLight.unk10 * btlLight.scale, second);
    } else {
        njCnkSetEasyLightIntensity(btlLight.unk10 * btlLight.scale * envDimCur, second);
    }
    njCalcVector(0, btlLightDirection, out);
    njCnkSetEasyLight(out[0], out[1], out[2]);
}
