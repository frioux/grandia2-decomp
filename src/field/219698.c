#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    s16 id;
    u8 type;
    u8 enabled;
    Vec position;
    Vec unk10;
    f32 near;
    f32 far;
    f32 unk24;
    Vec color;
    u8 pad34[8];
    f32 intensity;
    u8 pad40[8];
} FieldLight;

typedef struct {
    s32 count;
    s32 unk4;
    FieldLight lights[1];
} FieldLightSet;

typedef struct LightItem {
    s16 id;
    s16 light;
    Vec position;
    Vec direction;
    f32 intensity;
    f32 near;
    f32 far;
    Vec color;
    u8 pad34[4];
    struct LightItem *next;
} LightItem;

typedef struct {
    u8 pad0[0x40];
    LightItem sun;
} S249458;

extern S249458 *gFldLightViewList;
extern FieldLightSet *gFldPointLights;
extern s8 gModelLightDimStep;
extern f32 gFldLightDiffuseIntensity;
extern f32 gFldLightAmbientIntensity;
extern LightItem *gModelLightList;

void FldPointLightApplyChr(void) {
    f32 intensity;
    f32 scale;
    s32 count;
    s32 slot;
    s32 visible;
    f32 r;
    f32 g;
    f32 b;
    LightItem *item;
    FieldLight *light;
    FieldLightSet *set;
    S249458 *camera;

    scale = gFldLightDiffuseIntensity * ((4 - gModelLightDimStep) * 0.25f);
    set = gFldPointLights;
    light = &set->lights[1];
    visible = set->lights[1].enabled & 1;
    njCnkSetEasyLightIntensity(scale, gFldLightAmbientIntensity);
    njCnkSetEasyLightColor(set->lights[1].color.x, set->lights[1].color.y, set->lights[1].color.z);
    r = light->color.x * scale;
    g = light->color.y * scale;
    b = light->color.z * scale;
    njCnkSetEasyMultiLightColor(1, r, g, b);
    njCnkSetGaMultiLightColor(1, r, g, b);
    if (gModelLightList != NULL) {
        count = 1;
        njPushMatrixEx();
        slot = 2;
        njUnitMatrix(0);
        camera = gFldLightViewList;
        r = camera->sun.color.x;
        g = camera->sun.color.y;
        b = camera->sun.color.z;
        njCnkSetEasyMultiLightColor(1, r * scale, g * scale, b * scale);
        njCnkSetEasyMultiLightVector(camera->sun.position.x, camera->sun.position.y, camera->sun.position.z);
        njCnkSetEasyMultiLightSwitch(1, 1);
        item = gModelLightList;
        if (item != NULL) {
            do {
                light = &gFldPointLights->lights[item->light];
                count++;
                njCnkSetEasyMultiLightPoint(slot, item->position.x, item->position.y, item->position.z);
                njCnkSetEasyMultiLightRange(slot, light->near, light->far);
                intensity = item->intensity;
                r = item->color.x;
                g = item->color.y;
                b = item->color.z;
                njCnkSetEasyMultiLightColor(slot, r * intensity, g * intensity, b * intensity);
                njCnkSetEasyMultiLightSwitch(slot, 1);
                slot++;
                item = item->next;
                if (slot >= 5) {
                    break;
                }
            } while (item != NULL);
        }
        njCnkSetEasyMultiLight(count);
        slot = 2;
        njCnkSetEasyMultiLightMatrices();
        njPopMatrixEx();
        item = gModelLightList;
        if (item != NULL) {
            do {
                light = &gFldPointLights->lights[item->light];
                njCnkSetGaMultiLightPoint(slot, item->position.x, item->position.y, item->position.z);
                njCnkSetGaMultiLightRange(slot, light->near, light->far);
                intensity = item->intensity;
                r = item->color.x;
                g = item->color.y;
                b = item->color.z;
                njCnkSetGaMultiLightColor(slot, r * intensity, g * intensity, b * intensity);
                njCnkSetGaMultiLightSwitch(slot, 1);
                slot++;
                item = item->next;
                if (slot >= 5) {
                    break;
                }
            } while (item != NULL);
        }
    } else {
        njCnkSetEasyLight(gFldLightViewList->sun.position.x, gFldLightViewList->sun.position.y, gFldLightViewList->sun.position.z);
    }
    njPushMatrixEx();
    njUnitMatrix(0);
    njCnkSetGaMultiLightSwitch(1, 0);
    njCnkSetGaMultiLightMatrices();
    (*(s32(**)(void)) njPopMatrixExSlot)();
    if (visible) {
        njCnkSetGaMultiLightSwitch(1, 1);
    }
}
