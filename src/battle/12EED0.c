#include "common.h"
#include "slots.h"

typedef struct {
    f32 place[3];
    f32 scale[3];           /* +0xC */
    s32 turn[3];            /* +0x18 */
    f32 frame;              /* +0x24 */
    s32 motion;             /* +0x28 */
} Pose0012EED0;

typedef struct {
    Pose0012EED0 *pose;
    s32 size;               /* +0x4 */
    s32 head;               /* +0x8 */
    s32 span;               /* +0xC */
    s32 unk10;
    s32 count;              /* +0x14 */
    f32 from[4];            /* +0x18 */
    f32 to[4];              /* +0x28 */
} Trail0012EED0;

typedef struct {
    u8 pad0[8];
    f32 place[3];           /* +0x8 */
    s32 turn[3];            /* +0x14 */
    f32 scale[3];           /* +0x20 */
} Model0012EED0;

typedef struct {
    u8 pad0[0x20];
    Model0012EED0 *model;
} Unit0012EED0;

extern Trail0012EED0 *fxAfterimage;
extern void DrawViewSet(s32);

/* Draws the after images behind a unit, fading from one colour to another. */
void FxAfterimageDraw(Unit0012EED0 *unit) {
    Trail0012EED0 *trail = fxAfterimage;
    Pose0012EED0 *pose;
    Model0012EED0 *model;
    f32 colour[4];
    f32 part;
    f32 rest;
    s32 i;
    s32 j;
    s32 index;

    ((void (*)(s32)) *(s32 *)njControl3DSlot)(0x920);
    ((void (*)(u32, s32)) *(s32 *)njSetConstantAttrSlot)(0xFFFFFFFF, 0x800);
    ((void (*)(f32, f32)) *(s32 *)njCnkSetEasyLightIntensitySlot)(0.0f, 1.0f);
    colour[1] = colour[2] = colour[3] = 0.0f;
    for (i = 1; i <= trail->count; i++) {
        part = (f32)(i - 1) / (f32)(trail->count - 1);
        rest = 1.0f - part;
        colour[0] = trail->from[0] * rest + trail->to[0] * part - 1.0f;
        ((void (*)(f32 *)) *(s32 *)njSetConstantMaterialSlot)(colour);
        ((void (*)(f32, f32, f32)) *(s32 *)njCnkSetEasyLightColorSlot)(trail->from[1] * rest + trail->to[1] * part,
                                              trail->from[2] * rest + trail->to[2] * part,
                                              trail->from[3] * rest + trail->to[3] * part);
        ((void (*)(f32, f32, f32)) *(s32 *)njCnkSetEasyLightSlot)(0.0f, 1.0f, 0.0f);
        index = trail->head - i * trail->span / trail->count;
        if (index < 0) {
            index += trail->size;
        }
        pose = &fxAfterimage->pose[index];
        model = unit->model;
        model->place[0] = pose->place[0];
        model->turn[0] = pose->turn[0];
        model->place[1] = pose->place[1];
        model->turn[1] = pose->turn[1];
        model->place[2] = pose->place[2];
        model->turn[2] = pose->turn[2];
        model->scale[0] = pose->scale[0];
        model->scale[1] = pose->scale[1];
        model->scale[2] = pose->scale[2];
        ((void (*)(Model0012EED0 *, s32, f32)) *(s32 *)njCnkEasyDrawMotionSlot)(model, pose->motion, pose->frame);
    }
    colour[0] = colour[1] = colour[2] = colour[3] = 1.0f;
    ((void (*)(f32 *)) *(s32 *)njSetConstantMaterialSlot)(colour);
    ((void (*)(s32)) *(s32 *)njControl3DSlot)(0x100);
    DrawViewSet(0);
}
