#include "common.h"
#include "slots.h"

typedef struct {
    f32 level;
    f32 pad4;
    f32 ambientScale;
    f32 padC;
    f32 sunScale;
    f32 sun[3];
    u8 pad20[0x1C];
    f32 aim[3];
} Light00121D60;

typedef struct {
    u32 flags;
    f32 level;
    f32 place[3];
    f32 fade;
    f32 colour[3];
    f32 aim[2];
} Lamp00121D60;

typedef struct {
    s32 index[3];
    f32 fade;
    f32 ambient[3];
} Nearest00121D60;

extern Light00121D60 btlLight;
extern Lamp00121D60 btlLightSlots[];
extern Nearest00121D60 btlLightPicked;
extern f32 envDimCur;

/* Sets the scene light, the ambient light and the nearest three lamps. */
void EnvLightApplyForObject(s32 mode, f32 amount) {
    Light00121D60 *light;
    Lamp00121D60 *lamp;
    f32 r;
    f32 g;
    f32 b;
    s32 i;
    s32 slot;

    if (btlLightPicked.index[2] != 16) {
        njCnkSetEasyMultiLight(4);
    } else if (btlLightPicked.index[1] != btlLightPicked.index[2]) {
        njCnkSetEasyMultiLight(3);
    } else if (btlLightPicked.index[0] != btlLightPicked.index[1]) {
        njCnkSetEasyMultiLight(2);
    } else {
        njCnkSetEasyMultiLight(1);
    }
    light = &btlLight;
    if ((light->level > 0.0f) && (light->sunScale > 0.0f)) {
        if (mode == 1) {
            njCnkSetEasyMultiLightColor(1,
                                        ((light->sun[0] * light->sunScale) * light->level) * (1.0f - btlLightPicked.fade),
                                        ((light->sun[1] * light->sunScale) * light->level) * (1.0f - btlLightPicked.fade),
                                        ((light->sun[2] * light->sunScale) * light->level) * (1.0f - btlLightPicked.fade));
        } else {
            njCnkSetEasyMultiLightColor(1,
                                        (((light->sun[0] * light->sunScale) * light->level) * (1.0f - btlLightPicked.fade)) * envDimCur,
                                        (((light->sun[1] * light->sunScale) * light->level) * (1.0f - btlLightPicked.fade)) * envDimCur,
                                        (((light->sun[2] * light->sunScale) * light->level) * (1.0f - btlLightPicked.fade)) * envDimCur);
        }
        njCnkSetEasyMultiLightVector(light->aim[0], light->aim[1], light->aim[2]);
        njCnkSetEasyMultiLightSwitch(1, 1);
    } else {
        njCnkSetEasyMultiLightSwitch(1, 0);
    }
    r = ((light->sun[0] * light->ambientScale) * (1.0f - btlLightPicked.fade)) + (btlLightPicked.ambient[0] * btlLightPicked.fade);
    g = ((light->sun[1] * light->ambientScale) * (1.0f - btlLightPicked.fade)) + (btlLightPicked.ambient[1] * btlLightPicked.fade);
    b = ((light->sun[2] * light->ambientScale) * (1.0f - btlLightPicked.fade)) + (btlLightPicked.ambient[2] * btlLightPicked.fade);
    njCnkSetEasyMultiAmbient(((2.0f - r) * amount) + r,
                                ((2.0f - g) * amount) + g,
                                ((2.0f - b) * amount) + b);
    for (i = 0; i < 3; i++) {
        if (i == 0) {
            if (btlLightPicked.index[0] == 16) {
                break;
            }
            lamp = &btlLightSlots[btlLightPicked.index[0]];
            slot = 2;
        } else if (i == 1) {
            if (btlLightPicked.index[1] == 16) {
                break;
            }
            lamp = &btlLightSlots[btlLightPicked.index[1]];
            slot = 3;
        } else {
            if (btlLightPicked.index[2] == 16) {
                break;
            }
            lamp = &btlLightSlots[btlLightPicked.index[2]];
            slot = 4;
        }
        njCnkSetEasyMultiLightColor(slot,
                                    ((lamp->colour[0] * lamp->fade) * lamp->level) * (1.0f - btlLightPicked.fade),
                                    ((lamp->colour[1] * lamp->fade) * lamp->level) * (1.0f - btlLightPicked.fade),
                                    ((lamp->colour[2] * lamp->fade) * lamp->level) * (1.0f - btlLightPicked.fade));
        njCnkSetEasyMultiLightPoint(slot, lamp->place[0], lamp->place[1], lamp->place[2]);
        njCnkSetEasyMultiLightRange(slot, lamp->aim[0], lamp->aim[1]);
        njCnkSetEasyMultiLightSwitch(slot, 1);
    }
    njCnkSetEasyMultiLightMatrices();
}
