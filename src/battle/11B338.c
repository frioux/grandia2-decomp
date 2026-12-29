#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec0011B338;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Turn0011B338;
typedef struct {
    u8 pad0[8];
    Vec0011B338 pos;
    Turn0011B338 turn;
    Vec0011B338 scale;
} Model0011B338;
typedef struct Object0011B338 Object0011B338;
struct Object0011B338 {
    s32 type;
    s32 hidden;
    u32 flags;
    f32 alpha;
    u8 pad10[0x10];
    Model0011B338 *model;
    void *texture;
    s32 motion;
    s32 blended;
    u8 pad30[8];
    f32 frame;
    u8 pad3C[0x44];
    Vec0011B338 pos;
    u8 pad8C[0xC];
    Vec0011B338 offset;
    Turn0011B338 turn;
    u8 padB0[4];
    Vec0011B338 scale;
    u8 padC0[0x38];
    void (*before)(Object0011B338 *);
    void (*after)(Object0011B338 *);
    void (*update)(Object0011B338 *);
    void (*last)(Object0011B338 *);
};
typedef struct {
    s32 top;                    /* -1 when nothing is marked */
    void (*callback)(void *, s32);
    s32 marks[1];
} MarkStack0011B338;

extern MarkStack0011B338 modelNodeHook;
extern f32 btlUnitBlend[];
extern void FxUnitDraw(Object0011B338 *);
extern void BtlUnitPartDispToggle(s32);
extern s32 EnvLightPickNearest(Vec0011B338 *, Object0011B338 *);
extern void ModelDrawHooked(Model0011B338 *);
extern void ModelMultiDrawHooked(Model0011B338 *);
extern void FxAfterimageDraw(Object0011B338 *);
extern void DrawViewSet(s32);

/* Draws an object: its model at its place, posed by its motion (blended with a
   second one), faded by its alpha. */
void UnitDraw(Object0011B338 *object) {
    f32 colour[4];
    Model0011B338 *model;
    if (object->before != NULL) {
        object->before(object);
    }
    if (object->update != NULL) {
        object->update(object);
    }
    if ((object->flags & 1) && (object->alpha > 0.0f)) {
        FxUnitDraw(object);
        if (object->hidden != 0) {
            return;
        }
        if (object->alpha < 1.0f) {
            ((void (*)(s32))*(s32 *)njControl3DSlot)(0x920);
            ((void (*)(u32, s32))*(s32 *)njSetConstantAttrSlot)(0xFFFFFFFF, 0x800);
            colour[1] = colour[2] = colour[3] = 0.0f;
            colour[0] = object->alpha - 1.0f;
            ((void (*)(f32 *))*(s32 *)njSetConstantMaterialSlot)(colour);
        }
        BtlUnitPartDispToggle(object->type);
        ((void (*)(void *))*(s32 *)njSetTextureSlot)(object->texture);
        model = object->model;
        model->pos.x = object->pos.x + object->offset.x;
        model->turn.x = object->turn.x;
        model->pos.y = object->pos.y + object->offset.y;
        model->turn.y = object->turn.y;
        model->pos.z = object->pos.z + object->offset.z;
        model->turn.z = object->turn.z;
        model->scale.x = object->scale.x;
        model->scale.y = object->scale.y;
        model->scale.z = object->scale.z;
        if (modelNodeHook.top >= 0) {
            ((void (*)(s32, f32))*(s32 *)njSetCnkMotionSlot)(object->motion, object->frame);
            if (!EnvLightPickNearest(&object->pos, object)) {
                ModelDrawHooked(object->model);
                if ((btlUnitBlend[object->type] > 0.0f) || (object->flags & 0x10)) {
                    DrawViewSet(0);
                }
            } else {
                ModelMultiDrawHooked(object->model);
            }
            modelNodeHook.top = -1;
        } else {
            if (!EnvLightPickNearest(&object->pos, object)) {
                if (object->blended == 0) {
                    ((void (*)(Model0011B338 *, s32, f32))*(s32 *)njCnkEasyDrawMotionSlot)(object->model, object->motion, object->frame);
                } else {
                    ((void (*)(Model0011B338 *, s32, s32, f32))*(s32 *)njCnkEasyDrawShapeMotionSlot)(object->model, object->motion, object->blended, object->frame);
                }
                if ((btlUnitBlend[object->type] > 0.0f) || (object->flags & 0x10)) {
                    DrawViewSet(0);
                }
            } else {
                if (object->blended == 0) {
                    ((void (*)(Model0011B338 *, s32, f32))*(s32 *)njCnkEasyMultiDrawMotionSlot)(object->model, object->motion, object->frame);
                } else {
                    ((void (*)(Model0011B338 *, s32, s32, f32))*(s32 *)njCnkEasyMultiDrawShapeMotionSlot)(object->model, object->motion, object->blended, object->frame);
                }
            }
        }
        if (object->flags & 2) {
            FxAfterimageDraw(object);
        }
        colour[0] = colour[1] = colour[2] = colour[3] = 1.0f;
        ((void (*)(f32 *))*(s32 *)njSetConstantMaterialSlot)(colour);
        ((void (*)(s32))*(s32 *)njControl3DSlot)(0x100);
        BtlUnitPartDispToggle(object->type);
    }
    if (object->after != NULL) {
        object->after(object);
    }
    if (object->last != NULL) {
        object->last(object);
    }
}
