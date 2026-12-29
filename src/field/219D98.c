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
extern s16 gModelSpecularLevel;
extern f32 gFldLightDiffuseIntensity;
extern f32 gFldLightAmbientIntensity;
extern LightItem *gModelLightList;
extern f32 InvSqrt(f32);

void FldPointLightApplySimple(s32 mode) {
    f32 scale;
    f32 near;
    f32 far;
    f32 value;
    s32 slot;
    LightItem *item;
    FieldLight *light;

    scale = gFldLightDiffuseIntensity * ((4 - gModelLightDimStep) * 0.25f);
    if (mode != 2) {
        njCnkSetSimpleLightIntensity(scale, gFldLightAmbientIntensity);
        item = gModelLightList;
        if (item == NULL) {
            njCnkSetSimpleLightIntensity(scale + gModelSpecularLevel * 0.333f, gFldLightAmbientIntensity);
            item = &gFldLightViewList->sun;
            njCnkSetSimpleLight(item->position.x, item->position.y, item->position.z);
            njCnkSetSimpleLightColor(gFldPointLights->lights[1].color.x, gFldPointLights->lights[1].color.y,
                                     gFldPointLights->lights[1].color.z);
        } else {
            near = item->near;
            far = item->far;
            njCnkSetSimpleLight(item->direction.x, item->direction.y, item->direction.z);
            if (near <= far) {
                value = item->intensity;
            } else {
                value = InvSqrt(near);
                value = value * value;
                value *= far;
                value *= item->intensity;
            }
            if (gModelSpecularLevel != 0) {
                value += gModelSpecularLevel * 0.333f;
            }
            njCnkSetSimpleLightIntensity(value, gFldLightAmbientIntensity);
            njCnkSetSimpleLightColor(item->color.x, item->color.y, item->color.z);
            if (gModelLightList != NULL) {
                slot = 2;
                do {
                    if (item == NULL) {
                        break;
                    }
                    light = &gFldPointLights->lights[item->light];
                    njCnkSetEasyMultiLightPoint(slot, light->position.x, light->position.y,
                                                light->position.z);
                    njCnkSetEasyMultiLightRange(slot, light->near, light->far);
                    njCnkSetEasyMultiLightColor(slot, light->intensity * light->unk24,
                                                light->intensity * light->color.x,
                                                light->intensity * light->color.y);
                    slot++;
                    item = item->next;
                } while (slot < 5);
            }
        }
    } else {
        light = (FieldLight *) gFldLightViewList;
        light = (FieldLight *) &((S249458 *) light)->sun;
        (*(void (**)(s32, f32, f32, f32)) njCnkSetSimpleMultiLightColorSlot)(
            1, scale * gFldPointLights->lights[1].color.x, scale * gFldPointLights->lights[1].color.y,
            scale * gFldPointLights->lights[1].color.z);
        (*(void (**)(f32, f32, f32)) njCnkSetSimpleMultiLightVectorSlot)(light->position.x, light->position.y,
                                                                         light->position.z);
        (*(void (**)(s32, s32)) njCnkSetSimpleMultiLightSwitchSlot)(1, 1);
        if (gModelLightList != NULL) {
            slot = 2;
            item = gModelLightList;
            do {
                light = &gFldPointLights->lights[item->light];
                (*(void (**)(s32, f32, f32, f32)) njCnkSetSimpleMultiLightPointSlot)(
                    slot, item->position.x, item->position.y, item->position.z);
                (*(void (**)(s32, f32, f32)) njCnkSetSimpleMultiLightRangeSlot)(slot, light->near,
                                                                                light->far);
                (*(void (**)(s32, f32, f32, f32)) njCnkSetSimpleMultiLightColorSlot)(
                    slot, item->intensity * item->color.x, item->intensity * item->color.y,
                    item->intensity * item->color.z);
                item = item->next;
                (*(void (**)(s32, s32)) njCnkSetSimpleMultiLightSwitchSlot)(slot, 1);
                slot++;
                if (slot >= 5) {
                    break;
                }
            } while (item != NULL);
        }
        (*(void (**)(void)) njPushMatrixExSlot)();
        njUnitMatrix(0);
        njCnkSetSimpleMultiLightMatrices();
        (*(s32(**)(void)) njPopMatrixExSlot)();
    }
}
