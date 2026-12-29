/* The images that trail behind a unit: one unit at a time leaves them. */
#include "common.h"
#include "slots.h"
#include "btl_env.h"
#include "btl_files.h"
#include "btl_fx.h"
#include "btl_unit.h"

/* the unit in one frame */
typedef struct {
    NJS_VECTOR p;
    NJS_VECTOR scale;       /* +0xC */
    s32 angle[3];           /* +0x18 */
    f32 frame;              /* +0x24 */
    Motion *motion;
} AfterimagePose;

typedef struct {
    f32 alpha;
    f32 r, g, b;
} AfterimageColor;

typedef struct {
    AfterimagePose *poses;  /* the last frames, going round */
    s32 size;
    s32 head;               /* +0x8: the newest */
    s32 span;               /* +0xC: how far back the images go */
    s32 full;               /* +0x10: the span is as long as it gets */
    s32 count;              /* +0x14: of the images */
    AfterimageColor from;   /* +0x18: of the newest image */
    AfterimageColor to;     /* +0x28: of the oldest */
} Afterimage;

extern Afterimage *fxAfterimage;

void FxAfterimageUpdate(Actor *unit);

/* Lets a unit leave `count` images over the last `frames` frames, unless
 * another one does. */
void FxAfterimageStart(Actor *unit, s32 frames, s32 count) {
    if (fxAfterimage == NULL) {
        Afterimage *images;

        unit->visible |= UNIT_AFTERIMAGE;
        fxAfterimage = images = BattleAlloc(sizeof(Afterimage));
        images->poses = BattleAlloc(frames * sizeof(AfterimagePose));
        images->size = frames;
        images->count = count;
        images->head = 0;
        images->span = 0;
        images->full = 0;
        images->from.alpha = 0.4f;
        images->to.alpha = 0.2f;
        images->from.r = images->from.g = images->from.b = 0.5f;
        images->to.r = images->to.g = images->to.b = 0.5f;
        FxAfterimageUpdate(unit);
    }
}

void FxAfterimageStop(Actor *unit) {
    Afterimage *images = fxAfterimage;

    if (images != NULL) {
        unit->visible &= ~UNIT_AFTERIMAGE;
        BattleFree(images->poses);
        BattleFree(images);
        fxAfterimage = NULL;
    }
}

/* Records how the unit is now. */
void FxAfterimageUpdate(Actor *unit) {
    Afterimage *images = fxAfterimage;
    AfterimagePose *pose;

    if (++images->head >= images->size) {
        images->head = 0;
    }
    pose = &images->poses[images->head];
    pose->p = unit->position;
    pose->scale = unit->scale;
    pose->angle[0] = unit->angleX;
    pose->motion = unit->motion;
    pose->angle[1] = unit->angle;
    pose->frame = unit->frame;
    pose->angle[2] = unit->angleZ;
    if (!images->full && (images->head & 1)) {
        if (++images->span >= images->size - 1) {
            images->full = 1;
        }
    }
}

void FxAfterimageDraw(Actor *unit) {
    Afterimage *images = fxAfterimage;
    AfterimagePose *pose;
    NJS_OBJECT *model;
    f32 color[4];
    f32 part;
    f32 rest;
    s32 i;
    s32 index;

    njControl3D(0x920);
    njSetConstantAttr(0xFFFFFFFF, 0x800);
    njCnkSetEasyLightIntensity(0.0f, 1.0f);
    color[1] = color[2] = color[3] = 0.0f;
    for (i = 1; i <= images->count; i++) {
        part = (f32)(i - 1) / (f32)(images->count - 1);
        rest = 1.0f - part;
        color[0] = images->from.alpha * rest + images->to.alpha * part - 1.0f;
        njSetConstantMaterial(color);
        njCnkSetEasyLightColor(images->from.r * rest + images->to.r * part, images->from.g * rest + images->to.g * part,
                               images->from.b * rest + images->to.b * part);
        njCnkSetEasyLight(0.0f, 1.0f, 0.0f);
        index = images->head - i * images->span / images->count;
        if (index < 0) {
            index += images->size;
        }
        pose = &fxAfterimage->poses[index];
        model = unit->model;
        model->pos.x = pose->p.x;
        model->ang[0] = pose->angle[0];
        model->pos.y = pose->p.y;
        model->ang[1] = pose->angle[1];
        model->pos.z = pose->p.z;
        model->ang[2] = pose->angle[2];
        model->scl.x = pose->scale.x;
        model->scl.y = pose->scale.y;
        model->scl.z = pose->scale.z;
        njCnkEasyDrawMotion(model, pose->motion, pose->frame);
    }
    color[0] = color[1] = color[2] = color[3] = 1.0f;
    njSetConstantMaterial(color);
    njControl3D(0x100);
    DrawViewSet(0);
}
