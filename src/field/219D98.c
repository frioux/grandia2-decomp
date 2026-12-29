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

extern S249458 *D_00249458;
extern FieldLightSet *D_0024945C;
extern s8 D_0023AF16;
extern s16 D_0023AF1E;
extern f32 D_0023AF34;
extern f32 D_0023AF38;
extern LightItem *D_0023AF5C;
extern f32 InvSqrt(f32);

void func_00219D98(s32 mode) {
    f32 scale;
    f32 near;
    f32 far;
    f32 value;
    s32 slot;
    LightItem *item;
    FieldLight *light;

    scale = D_0023AF34 * ((4 - D_0023AF16) * 0.25f);
    if (mode != 2) {
        njCnkSetSimpleLightIntensity(scale, D_0023AF38);
        item = D_0023AF5C;
        if (item == NULL) {
            njCnkSetSimpleLightIntensity(scale + D_0023AF1E * 0.333f, D_0023AF38);
            item = &D_00249458->sun;
            njCnkSetSimpleLight(item->position.x, item->position.y, item->position.z);
            njCnkSetSimpleLightColor(D_0024945C->lights[1].color.x, D_0024945C->lights[1].color.y,
                                     D_0024945C->lights[1].color.z);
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
            if (D_0023AF1E != 0) {
                value += D_0023AF1E * 0.333f;
            }
            njCnkSetSimpleLightIntensity(value, D_0023AF38);
            njCnkSetSimpleLightColor(item->color.x, item->color.y, item->color.z);
            if (D_0023AF5C != NULL) {
                slot = 2;
                do {
                    if (item == NULL) {
                        break;
                    }
                    light = &D_0024945C->lights[item->light];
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
        light = (FieldLight *) D_00249458;
        light = (FieldLight *) &((S249458 *) light)->sun;
        (*(void (**)(s32, f32, f32, f32)) njCnkSetSimpleMultiLightColorSlot)(
            1, scale * D_0024945C->lights[1].color.x, scale * D_0024945C->lights[1].color.y,
            scale * D_0024945C->lights[1].color.z);
        (*(void (**)(f32, f32, f32)) njCnkSetSimpleMultiLightVectorSlot)(light->position.x, light->position.y,
                                                                         light->position.z);
        (*(void (**)(s32, s32)) njCnkSetSimpleMultiLightSwitchSlot)(1, 1);
        if (D_0023AF5C != NULL) {
            slot = 2;
            item = D_0023AF5C;
            do {
                light = &D_0024945C->lights[item->light];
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
        (*(void (**)(s32)) njUnitMatrixSlot)(0);
        (*(void (**)(void)) njCnkSetSimpleMultiLightMatricesSlot)();
        (*(s32(**)(void)) njPopMatrixExSlot)();
    }
}
