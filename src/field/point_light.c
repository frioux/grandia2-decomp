/*
 * The map's point lights: the list, its changes with the time of day, and
 * lighting models with the lights near them.
 */

#include "common.h"
#include "field_matrix.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"
#include "ninja.h"
#include "field_light.h"
#include "field_map.h"


typedef struct {
    s32 count;
    s32 capacity;
    FieldLight lights[1];
} PointLightSet;

/* a light as the view sees it, linked into the list of those reaching a model */
typedef struct LightView {
    s16 active;
    s16 light;
    f32 pos[3];
    f32 direction[3]; /* from it to the model, of length 1 */
    f32 intensity;
    f32 distance;     /* squared, as is range */
    f32 range;
    f32 color[3];
    struct LightView *prev;
    struct LightView *next;
} LightView;

/* views[0] is unused, views[1] the sun */
typedef struct {
    s32 unk0;
    LightView views[32];
} LightViewList;

extern f32 gLightSpecThreshold[3];
extern f32 gLightSpecOffset[3];
extern PointLightSet *gFldPointLights;
extern LightViewList *gFldLightViewList;
extern void *FieldStaticAlloc32(s32);
extern void LightSetColorDraw(FieldLight *, f32, f32, f32);
extern void LightSetDirectionDraw(FieldLight *, f32 *);
extern void LightSetDirectionXYZDraw(FieldLight *, f32, f32, f32);
extern void LightSetSpotAnglesDraw(FieldLight *, f32, f32);
extern void LightSetRangeDraw(FieldLight *, f32, f32);
extern void LightSetPositionXYZDraw(FieldLight *, f32, f32, f32);
extern u8 *gSaveTimeOfDayPtr;
extern f32 gFldLightColorB;
extern f32 gFldLightColorR;
extern f32 gFldLightColorG;
extern f32 gFldLightAmbientIntensityCopy;
extern f32 gFldLightAmbientIntensity;
extern f32 gFldLightDiffuseIntensity;
extern u8 gModelPointLightsApplied;
extern LightView *gModelLightList;
extern s8 gModelLightDimStep;
extern s16 gModelSpecularLevel;
extern s16 gModelSpecularMode;

void FldPointLightApplyGlobal(void);
void FldPointLightBuildViewList(void);
void FldPointLightApplyEasy(s32 unused);
void FldPointLightApplySimple(s32 mode);
void FldPointLightApplyGa(s32 unused);

#define VEC_SUFFIX Light
#include "field_vec_funcs.h"

void LightSetSpecThreshold(f32 x, f32 y, f32 z) {
    gLightSpecThreshold[0] = x;
    gLightSpecThreshold[1] = y;
    gLightSpecThreshold[2] = z;
}

void LightGetSpecThreshold(f32 *x, f32 *y, f32 *z) {
    if (x != NULL) {
        *x = gLightSpecThreshold[0];
    }
    if (y != NULL) {
        *y = gLightSpecThreshold[1];
    }
    if (z != NULL) {
        *z = gLightSpecThreshold[2];
    }
}

void LightSetSpecOffset(f32 x, f32 y, f32 z) {
    gLightSpecOffset[0] = x;
    gLightSpecOffset[1] = y;
    gLightSpecOffset[2] = z;
}

void LightGetSpecOffset(f32 *x, f32 *y, f32 *z) {
    if (x != NULL) {
        *x = gLightSpecOffset[0];
    }
    if (y != NULL) {
        *y = gLightSpecOffset[1];
    }
    if (z != NULL) {
        *z = gLightSpecOffset[2];
    }
}

/* hangs a light on a part of a model */
void FldPointLightAttachPart(FieldLight *light, ChrModel *model, s32 id) {
    FieldNode *part;
    PartTex *entry;

    if (model != NULL) {
        light->flags |= FIELD_LIGHT_PART;
        part = ChrModelFindPart(model, id);
        if (part != NULL) {
            entry = PartTexFind(part);
            if (entry == NULL) {
                entry = PartTexFindFree();
                entry->owner = model;
                entry->part = part;
                entry->uses++;
            }
            light->target = entry->matrix;
        }
    }
}

void FldPointLightInit(void) {
    f32 direction[3];
    f32 x;
    f32 y;
    f32 z;
    FieldLight *light;
    s32 i;

    gFldPointLights = FieldStaticAlloc32(0x1200);
    gFldLightViewList = FieldStaticAlloc32(0x784);
    gFldPointLights->count = 7;
    gFldPointLights->capacity = 0x40;
    light = FldPointLightGet(0);
    light->number = 1;
    light->kind = 0;
    light->flags = 1;
    light->target = NULL;
    LightSetColorDraw(light, 1.0f, 1.0f, 1.0f);
    light->intensity[0] = 0.4f;
    LightSetDirectionXYZDraw(light, 0.0f, -1.0f, 0.0f);
    LightSetPositionXYZDraw(light, 0.0f, 300.0f, 0.0f);
    light->ambient = 0.0f;
    LightSetColorDraw(light, 1.0f, 1.0f, 1.0f);
    LightSetRangeDraw(light, 400.0f, 1000.0f);
    LightSetSpotAnglesDraw(light, 10.0f, 30.0f);
    light = FldPointLightGet(1);
    light->target = NULL;
    light->flags = 1;
    light->number = 2;
    light->kind = 2;
    LightSetColorDraw(light, 1.0f, 1.0f, 1.0f);
    light->intensity[0] = 0.7f;
    light->ambient = 0.0f;
    LightSetPositionXYZDraw(light, 0.0f, 300.0f, 0.0f);
    LightSetRangeDraw(light, 400.0f, 1000.0f);
    LightSetSpotAnglesDraw(light, 10.0f, 30.0f);
    x = njSin(-0x6000);
    x *= njCos(0x2000);
    direction[0] = x;
    z = njCos(-0x6000);
    z *= njCos(0x2000);
    direction[2] = z;
    y = njTan(0x2000);
    direction[1] = -y * sqrtf(direction[0] * direction[0] + direction[2] * direction[2]);
    LightSetDirectionDraw(light, direction);
    light->target = NULL;
    LightSetRangeDraw(light, 400.0f, 5000.0f);
    LightSetSpotAnglesDraw(light, 10.0f, 30.0f);
    light = FldPointLightGet(2);
    light->number = 3;
    light->kind = 1;
    light->flags = 1;
    LightSetColorDraw(light, -0.1f, -0.1f, 0.1f);
    light->intensity[0] = 1.0f;
    LightSetDirectionXYZDraw(light, 0.0f, -1.0f, 0.0f);
    LightSetPositionXYZDraw(light, 0.0f, 300.0f, 0.0f);
    LightSetRangeDraw(light, 400.0f, 5000.0f);
    LightSetSpotAnglesDraw(light, 10.0f, 30.0f);
    LightSetColorDraw(light, 1.0f, 1.0f, 1.0f);
    light->ambient = 0.0f;
    gFldPointLights->count = 0x40;
    for (i = 3; i < gFldPointLights->count; i++) {
        light = FldPointLightGet(i);
        light->number = i + 1;
        light->flags = 0;
        light->target = NULL;
        light->kind = 3;
        LightSetDirectionXYZDraw(light, 0.0f, -1.0f, 0.0f);
        LightSetPositionXYZDraw(light, 0.0f, 300.0f, 0.0f);
        LightSetColorDraw(light, 1.0f, 1.0f, 1.0f);
        LightSetRangeDraw(light, 400.0f, 5000.0f);
        LightSetSpotAnglesDraw(light, 10.0f, 30.0f);
        light->intensity[0] = 0.7f;
    }
    gFldPointLights->count = 7;
    gFldPointLights->lights[1].flags = FIELD_LIGHT_ON;
    SLOT_AS_INT(njCnkSetEasyMultiLight)(4);
    njCnkSetSimpleMultiLight(4);
    func_0025DC70();
    njCnkSetGaMultiLightNum(4);
    njCnkSetGaMultiExtraColorSwitch(1);
    func_0025E0B8(0);
    SpecSetOffset(1.0f, 1.0f, 1.0f);
    SpecSetExponent(0);
    SpecSetThreshold(1.0f, 1.0f, 1.0f);
    LightSetCalcThreshold(100.0f);
}

/* sets the first three lights as the map has them at this time of the day */
void FldPointLightApplyTime(void) {
    MapTimeSetting *setting;
    MapTimeSetting *times;
    s32 time;
    FieldLight *light;
    f32 pitch;
    f32 yaw;
    f32 x;
    f32 y;
    f32 z;

    time = *gSaveTimeOfDayPtr;
    times = FldCamConfigGet()->times;
    if (times == NULL) {
        return;
    }
    light = FldPointLightGet(0);
    setting = &times[time];
    light->flags = setting->flags & MAP_TIME_AMBIENT;
    light->intensity[0] = setting->ambient;
    light->color[0] = setting->ambientColor[0];
    light->color[1] = setting->ambientColor[1];
    light->color[2] = setting->ambientColor[2];
    pitch = setting->sunPitch;
    yaw = setting->sunYaw;
    light = FldPointLightGet(1);
    {
        u64 flags = setting->flags;

        light->flags = (flags & MAP_TIME_SUN) >> 1;
    }
    x = njSin((s32) (yaw * 65536.0 / 360.0));
    x = x * njCos((s32) (pitch * 65536.0 / 360.0));
    z = njCos((s32) (yaw * 65536.0 / 360.0));
    z = z * njCos((s32) (pitch * 65536.0 / 360.0));
    y = -njTan((s32) (pitch * 65536.0 / 360.0)) * sqrtf(x * x + z * z);
    light->direction[0] = x;
    light->direction[2] = z;
    light->direction[1] = y;
    light->intensity[0] = setting->sunDiffuse;
    light->intensity[1] = setting->sunSpecular;
    light->color[0] = setting->sunColor[0];
    light->color[1] = setting->sunColor[1];
    light->color[2] = setting->sunColor[2];
    light = FldPointLightGet(2);
    {
        u64 flags = setting->flags;

        light->flags = (flags & MAP_TIME_EXTRA) >> 2;
    }
    light->intensity[0] = setting->extra;
    light->color[0] = setting->extraColor[0];
    light->color[1] = setting->extraColor[1];
    light->color[2] = setting->extraColor[2];
    SpecSetOffset(setting->specOffset[0], setting->specOffset[1], setting->specOffset[2]);
    LightSetSpecOffset(setting->specOffset[0], setting->specOffset[1], setting->specOffset[2]);
    SpecSetExponent(0);
    SpecSetThreshold(setting->specThreshold[0], setting->specThreshold[1], setting->specThreshold[2]);
    LightSetSpecThreshold(setting->specThreshold[0], setting->specThreshold[1], setting->specThreshold[2]);
}

void FldPointLightSetupRender(void) {
    FieldLight *light;
    f32 *q;
    func_002574C8(gFldPointLights->lights[0].color[0] * gFldPointLights->lights[0].intensity[0], gFldPointLights->lights[0].color[1] * gFldPointLights->lights[0].intensity[0], gFldPointLights->lights[0].color[2] * gFldPointLights->lights[0].intensity[0]);
    njCnkSetEasyMultiLight(4);
    njCnkSetSimpleMultiLight(4);
    func_0025DC70();
    njCnkSetGaMultiLightNum(4);
    njCnkSetGaMultiExtraColorSwitch(1);
    func_0025E0B8(0);
    q = &gLightSpecOffset[0];
    q++;
    SpecSetOffset(gLightSpecOffset[0], *(q++), *q);
    SpecSetExponent(0);
    q = &gLightSpecThreshold[0];
    q++;
    SpecSetThreshold(gLightSpecThreshold[0], *(q++), *q);
    light = &gFldPointLights->lights[0];
    gFldLightAmbientIntensityCopy = 0.0f;
    {
        f32 g = light->color[0];
        gFldLightColorR = g;
        gFldLightColorG = g;
        gFldLightColorB = g;
    }
    gFldLightAmbientIntensity = 0.0f;
    gFldLightDiffuseIntensity = 0.0f;
    if (light->flags & 1) {
        gFldLightAmbientIntensity = (gFldLightAmbientIntensityCopy = light->intensity[0]);
        gFldLightAmbientIntensityCopy = light->intensity[0];
    }
    light = &gFldPointLights->lights[1];
    if (light->flags & 1) {
        gFldLightDiffuseIntensity = light->intensity[0];
    }
    gModelPointLightsApplied = 0;
    FldPointLightBuildViewList();
    FldPointLightApplyGlobal();
}

void FldPointLightApplyGlobal(void) {
    f32 v[4];
    FieldLight *src;
    f32 x;
    f32 y;
    f32 z;
    LightView *sun;

    src = &gFldPointLights->lights[1];
    v[0] = src->direction[0];
    v[1] = src->direction[1];
    v[2] = src->direction[2];
    v[3] = 0.0f;
    MtxTransformFull(v, v);
    y = v[1];
    z = v[2];
    njCnkSetEasyLight(v[0], y, z);
    njCnkSetEasyLightIntensity(gFldLightDiffuseIntensity, gFldLightAmbientIntensity);
    njCnkSetEasyLightColor(gFldLightColorR, gFldLightColorG, gFldLightColorB);
    x = gFldLightColorR * gFldLightAmbientIntensity;
    y = gFldLightColorG * gFldLightAmbientIntensity;
    z = gFldLightColorB * gFldLightAmbientIntensity;
    njCnkSetEasyMultiAmbient(x, y, z);
    njCnkSetSimpleMultiAmbient(x, y, z);
    njCnkSetGaMultiAmbient(x, y, z);
    sun = &gFldLightViewList->views[1];
    njCnkSetEasyMultiLightVector(sun->pos[0], sun->pos[1], sun->pos[2]);
    njCnkSetEasyMultiLightColor(1, src->color[0] * gFldLightDiffuseIntensity, src->color[1] * gFldLightDiffuseIntensity,
                                               src->color[2] * gFldLightDiffuseIntensity);
    njCnkSetGaMultiLightVector(src->direction[0], src->direction[1], src->direction[2]);
    njCnkSetGaMultiLightColor(1, src->color[0] * gFldLightDiffuseIntensity, src->color[1] * gFldLightDiffuseIntensity,
                                               src->color[2] * gFldLightDiffuseIntensity);
    src = &gFldPointLights->lights[2];
    if (src->flags & 1) {
        njCnkSetGaMultiExtraColorSwitch(1);
    } else {
        njCnkSetGaMultiExtraColorSwitch(0);
    }
    njCnkSetGaMultiExtraColor(src->color[0], src->color[1], src->color[2]);
    njCnkSetEasyMultiLightMatrices();
    njCnkSetSimpleMultiLightMatrices();
    SpecSetOffset(gLightSpecOffset[0], gLightSpecOffset[1], gLightSpecOffset[2]);
    SpecSetThreshold(gLightSpecThreshold[0], gLightSpecThreshold[1], gLightSpecThreshold[2]);
    njCnkSetGaMultiLightMatrices();
}

/* fills the view list: the sun and each enabled light, where it is as the view sees it */
void FldPointLightBuildViewList(void) {
    f32 v[4];
    s32 count;
    s32 i;
    FieldLight *src;
    LightView *view;
    FieldLight *first;
    LightViewList *list;
    ChrModel *target;

    first = &gFldPointLights->lights[1];
    count = gFldPointLights->count;
    v[0] = gFldPointLights->lights[1].direction[0];
    list = gFldLightViewList;
    v[1] = gFldPointLights->lights[1].direction[1];
    v[2] = gFldPointLights->lights[1].direction[2];
    v[3] = 0.0f;
    MtxTransformFull(v, v);
    list->views[1].active = 1;
    view = &list->views[1];
    list->views[1].pos[0] = v[0];
    view->next = NULL;
    view->prev = NULL;
    list->views[1].pos[1] = v[1];
    list->views[1].pos[2] = v[2];
    list->views[1].direction[0] = v[0];
    list->views[1].direction[1] = v[1];
    list->views[1].direction[2] = v[2];
    view->intensity = first->intensity[0];
    view->color[0] = first->color[0];
    view->color[1] = first->color[1];
    view->color[2] = first->color[2];
    for (i = 3; i < count; i++) {
        src = &gFldPointLights->lights[i];
        view = &gFldLightViewList->views[i];
        if (!(src->flags & 1)) {
            view->active = 0;
            continue;
        }
        target = src->target;
        if (target == 0) {
            v[0] = src->pos[0];
            v[1] = src->pos[1];
            v[2] = src->pos[2];
            v[3] = 1.0f;
            MtxTransformFull(v, v);
        } else {
            if (src->flags & FIELD_LIGHT_PART) {
                v[0] = src->pos[0];
                v[1] = src->pos[1];
                v[2] = src->pos[2];
                v[3] = 1.0f;
                njPushMatrixEx();
                MtxLoad(src->target);
                MtxTransformFull(v, v);
                njPopMatrixEx();
            } else if (target->attr & CHR_MODEL_ATTACHED) {
                njPushMatrixEx();
                MtxLoad(target->attached);
                v[0] = src->pos[0] + target->pos[0];
                v[1] = src->pos[1] + target->pos[1];
                v[2] = src->pos[2] + target->pos[2];
                v[3] = 1.0f;
                MtxTransformFull(v, v);
                njPopMatrixEx();
            } else {
                v[0] = src->pos[0] + target->pos[0];
                v[1] = src->pos[1] + target->pos[1];
                v[2] = src->pos[2] + target->pos[2];
                v[3] = 1.0f;
                MtxTransformFull(v, v);
            }
        }
        view->active = 1;
        view->pos[0] = v[0];
        view->next = NULL;
        view->prev = NULL;
        view->pos[1] = v[1];
        view->pos[2] = v[2];
        view->intensity = src->intensity[0];
        view->color[0] = src->color[0];
        view->color[1] = src->color[1];
        view->color[2] = src->color[2];
    }
    gModelLightList = NULL;
}

/* links the lights that reach a point into gModelLightList, nearest first, and counts them */
s32 FldPointLightCollect(f32 *at, f32 extra) {
    f32 center[8];
    LightView *node;
    LightView *other;
    f32 *p;
    FieldLight *body;
    f32 dx, dy, dz, len, d2, reach, radius;
    s32 count;
    s32 found = 0;
    s32 i;

    p = at;
    center[0] = *p++;
    center[1] = *p++;
    center[2] = *p;
    center[3] = 1.0f;
    gModelLightList = NULL;
    count = gFldPointLights->count;
    MtxTransformFull(center, center);
    for (i = 3; i < count; i++) {
        node = &gFldLightViewList->views[i];
        body = &gFldPointLights->lights[i];
        if (node->active == 0)
            continue;
        p = center;
        dx = p[0] - node->pos[0];
        dy = p[1] - node->pos[1];
        dz = p[2] - node->pos[2];
        d2 = dx * dx + dy * dy + dz * dz;
        reach = body->range[1] + extra;
        reach *= reach;
        len = InvSqrt(d2);
        if (d2 > reach)
            continue;
        if (gModelLightList == NULL) {
            gModelLightList = node;
            node->prev = NULL;
            node->next = NULL;
        } else {
            other = gModelLightList;
            do {
                if (d2 < other->distance) {
                    if (other->prev != NULL) {
                        other->prev->next = node;
                        node->prev = other->prev;
                        other->prev = node;
                        node->next = other;
                    } else {
                        node->next = other;
                        node->prev = NULL;
                        gModelLightList = node;
                        other->prev = node;
                    }
                    break;
                }
                if (other->next == NULL) {
                    other->next = node;
                    node->prev = other;
                    node->next = NULL;
                    break;
                }
                other = other->next;
            } while (other != NULL);
        }
        found++;
        radius = body->range[0];
        node->light = i;
        node->distance = d2;
        node->range = radius * radius;
        node->direction[0] = dx * len;
        node->direction[1] = dy * len;
        node->direction[2] = dz * len;
    }
    return found;
}

void FldPointLightApplyChr(void) {
    f32 intensity;
    f32 scale;
    s32 count;
    s32 slot;
    s32 visible;
    f32 r;
    f32 g;
    f32 b;
    LightView *item;
    FieldLight *light;
    PointLightSet *set;
    LightViewList *list;

    scale = gFldLightDiffuseIntensity * ((4 - gModelLightDimStep) * 0.25f);
    set = gFldPointLights;
    light = &set->lights[1];
    visible = set->lights[1].flags & 1;
    njCnkSetEasyLightIntensity(scale, gFldLightAmbientIntensity);
    njCnkSetEasyLightColor(set->lights[1].color[0], set->lights[1].color[1], set->lights[1].color[2]);
    r = light->color[0] * scale;
    g = light->color[1] * scale;
    b = light->color[2] * scale;
    njCnkSetEasyMultiLightColor(1, r, g, b);
    njCnkSetGaMultiLightColor(1, r, g, b);
    if (gModelLightList != NULL) {
        count = 1;
        njPushMatrixEx();
        slot = 2;
        njUnitMatrix(0);
        list = gFldLightViewList;
        r = list->views[1].color[0];
        g = list->views[1].color[1];
        b = list->views[1].color[2];
        njCnkSetEasyMultiLightColor(1, r * scale, g * scale, b * scale);
        njCnkSetEasyMultiLightVector(list->views[1].pos[0], list->views[1].pos[1], list->views[1].pos[2]);
        njCnkSetEasyMultiLightSwitch(1, 1);
        item = gModelLightList;
        if (item != NULL) {
            do {
                light = &gFldPointLights->lights[item->light];
                count++;
                njCnkSetEasyMultiLightPoint(slot, item->pos[0], item->pos[1], item->pos[2]);
                njCnkSetEasyMultiLightRange(slot, light->range[0], light->range[1]);
                intensity = item->intensity;
                r = item->color[0];
                g = item->color[1];
                b = item->color[2];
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
                njCnkSetGaMultiLightPoint(slot, item->pos[0], item->pos[1], item->pos[2]);
                njCnkSetGaMultiLightRange(slot, light->range[0], light->range[1]);
                intensity = item->intensity;
                r = item->color[0];
                g = item->color[1];
                b = item->color[2];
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
        njCnkSetEasyLight(gFldLightViewList->views[1].pos[0], gFldLightViewList->views[1].pos[1], gFldLightViewList->views[1].pos[2]);
    }
    njPushMatrixEx();
    njUnitMatrix(0);
    njCnkSetGaMultiLightSwitch(1, 0);
    njCnkSetGaMultiLightMatrices();
    njPopMatrixEx();
    if (visible) {
        njCnkSetGaMultiLightSwitch(1, 1);
    }
}

void FldPointLightApplyToModel(s32 flags, s32 mode) {
    s32 method = flags & 6;

    if (method == 0) {
        FldPointLightApplyEasy(mode);
    }
    if (method == 2) {
        FldPointLightApplySimple(mode);
    }
    if (method == 4) {
        FldPointLightApplyGa(mode);
    }
}

void FldPointLightApplyEasy(s32 unused) {
    f32 scale;
    s32 slot;
    s32 count;
    LightView *item;
    LightViewList *list;

    scale = gFldLightDiffuseIntensity * ((4 - gModelLightDimStep) * 0.25f);
    if (gModelLightList == NULL) {
        f32 *color;
        f32 r;
        f32 g;

        njCnkSetEasyLightIntensity(scale + (gModelSpecularLevel * 0.333f), gFldLightAmbientIntensity);
        njCnkSetEasyLight(gFldLightViewList->views[1].pos[0], gFldLightViewList->views[1].pos[1], gFldLightViewList->views[1].pos[2]);
        if (0.0f < gFldLightDiffuseIntensity) {
            color = &gFldPointLights->lights[1].color;
        } else {
            color = &gFldPointLights->lights[0].color;
        }
        r = *color++;
        g = *color++;
        njCnkSetEasyLightColor(r, g, *color);
        return;
    }
    njPushMatrixEx();
    count = 1;
    njUnitMatrix(0);
    list = gFldLightViewList;
    njCnkSetEasyMultiLightColor(1, scale * gFldPointLights->lights[1].color[0], scale * gFldPointLights->lights[1].color[1],
                                scale * gFldPointLights->lights[1].color[2]);
    njCnkSetEasyMultiLightVector(list->views[1].pos[0], list->views[1].pos[1], list->views[1].pos[2]);
    njCnkSetEasyMultiLightSwitch(1, 1);
    if (gModelLightList != NULL) {
        item = gModelLightList;
        slot = 2;
        do {
            FieldLight *light = &gFldPointLights->lights[item->light];
            count++;
            njCnkSetEasyMultiLightPoint(slot, item->pos[0], item->pos[1], item->pos[2]);
            njCnkSetEasyMultiLightRange(slot, light->range[0], light->range[1]);
            njCnkSetEasyMultiLightColor(slot, item->color[0] * item->intensity, item->color[1] * item->intensity, item->color[2] * item->intensity);
            njCnkSetEasyMultiLightSwitch(slot, 1);
            item = item->next;
            slot++;
            if (slot >= 5) {
                break;
            }
        }
        while (item != 0);
    }
    njCnkSetEasyMultiLight(count);
    njCnkSetEasyMultiLightMatrices();
    njPopMatrixEx();
}

void FldPointLightApplySimple(s32 mode) {
    LightView *sun;
    f32 scale;
    f32 near;
    f32 far;
    f32 value;
    s32 slot;
    LightView *item;
    FieldLight *light;

    scale = gFldLightDiffuseIntensity * ((4 - gModelLightDimStep) * 0.25f);
    if (mode != 2) {
        njCnkSetSimpleLightIntensity(scale, gFldLightAmbientIntensity);
        item = gModelLightList;
        if (item == NULL) {
            njCnkSetSimpleLightIntensity(scale + gModelSpecularLevel * 0.333f, gFldLightAmbientIntensity);
            item = &gFldLightViewList->views[1];
            njCnkSetSimpleLight(item->pos[0], item->pos[1], item->pos[2]);
            njCnkSetSimpleLightColor(gFldPointLights->lights[1].color[0], gFldPointLights->lights[1].color[1],
                                     gFldPointLights->lights[1].color[2]);
        } else {
            near = item->distance;
            far = item->range;
            njCnkSetSimpleLight(item->direction[0], item->direction[1], item->direction[2]);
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
            njCnkSetSimpleLightColor(item->color[0], item->color[1], item->color[2]);
            if (gModelLightList != NULL) {
                slot = 2;
                do {
                    if (item == NULL) {
                        break;
                    }
                    light = &gFldPointLights->lights[item->light];
                    njCnkSetEasyMultiLightPoint(slot, light->pos[0], light->pos[1],
                                                light->pos[2]);
                    njCnkSetEasyMultiLightRange(slot, light->range[0], light->range[1]);
                    /* the ambient level, red and green as red, green and blue; it looks
                     * unintended */
                    njCnkSetEasyMultiLightColor(slot, light->intensity[0] * light->ambient,
                                                light->intensity[0] * light->color[0],
                                                light->intensity[0] * light->color[1]);
                    slot++;
                    item = item->next;
                } while (slot < 5);
            }
        }
    } else {
        sun = gFldLightViewList->views;
        sun++;
        njCnkSetSimpleMultiLightColor(1, scale * gFldPointLights->lights[1].color[0], scale * gFldPointLights->lights[1].color[1],
            scale * gFldPointLights->lights[1].color[2]);
        njCnkSetSimpleMultiLightVector(sun->pos[0], sun->pos[1],
                                                                         sun->pos[2]);
        njCnkSetSimpleMultiLightSwitch(1, 1);
        if (gModelLightList != NULL) {
            slot = 2;
            item = gModelLightList;
            do {
                light = &gFldPointLights->lights[item->light];
                njCnkSetSimpleMultiLightPoint(slot, item->pos[0], item->pos[1], item->pos[2]);
                njCnkSetSimpleMultiLightRange(slot, light->range[0],
                                                                                light->range[1]);
                njCnkSetSimpleMultiLightColor(slot, item->intensity * item->color[0], item->intensity * item->color[1],
                    item->intensity * item->color[2]);
                item = item->next;
                njCnkSetSimpleMultiLightSwitch(slot, 1);
                slot++;
                if (slot >= 5) {
                    break;
                }
            } while (item != NULL);
        }
        njPushMatrixEx();
        njUnitMatrix(0);
        njCnkSetSimpleMultiLightMatrices();
        njPopMatrixEx();
    }
}

void FldPointLightApplyGa(s32 unused) {
    LightView *node;
    PointLightSet *set;
    FieldLight *light;
    f32 scale;
    s32 sunOn;
    s32 i;
    njCnkSetGaMultiLightSwitch(0, 0);
    set = gFldPointLights;
    sunOn = set->lights[1].flags & 1;
    scale = gFldLightDiffuseIntensity * ((4 - gModelLightDimStep) * 0.25f);
    /* green for blue as well, which looks unintended */
    njCnkSetGaMultiLightColor(1, scale * set->lights[1].color[0], scale * set->lights[1].color[1], scale * set->lights[1].color[1]);
    if (gModelSpecularLevel != 0) {
        njCnkSetGaMultiLightSpecular(1, 1);
        njCnkSetGaMultiLightSpecularIntensity(1, gModelSpecularLevel * 0.333f);
        njCnkSetGaMultiLightAlpha(1, 1.0f);
        SpecSetExponent(gModelSpecularMode);
    } else {
        njCnkSetGaMultiLightSpecular(1, 0);
    }
    if (gModelLightList != NULL) {
        node = gModelLightList;
        for (i = 2; i < 5 && node != 0; i++) {
            light = &gFldPointLights->lights[node->light];
            njCnkSetGaMultiLightSwitch(i, 1);
            njCnkSetGaMultiLightPoint(i, node->pos[0], node->pos[1], node->pos[2]);
            njCnkSetGaMultiLightRange(i, light->range[0], light->range[1]);
            njCnkSetGaMultiLightColor(i, node->intensity * node->color[0], node->intensity * node->color[1], node->intensity * node->color[2]);
            if (gModelSpecularLevel != 0) {
                njCnkSetGaMultiLightSpecular(i, 1);
                njCnkSetGaMultiLightSpecularIntensity(i, gModelSpecularLevel * 0.333f);
                SpecSetExponent(gModelSpecularMode);
            } else {
                njCnkSetGaMultiLightSpecular(i, 0);
            }
            node = node->next;
        }
    }
    njPushMatrixEx();
    njUnitMatrix(0);
    njCnkSetGaMultiLightSwitch(1, 0);
    njCnkSetGaMultiLightMatrices();
    njPopMatrixEx();
    if (sunOn != 0) {
        njCnkSetGaMultiLightSwitch(1, 1);
    }
}

s32 FldPointLightGetCount(void) {
    return gFldPointLights->count;
}

s32 FldPointLightSetCount(s32 count) {
    gFldPointLights->count = count;
    return count;
}

FieldLight *FldPointLightGet(s32 index) {
    if ((index >= gFldPointLights->count) || (index < 0)) {
        return NULL;
    }
    return &gFldPointLights->lights[index];
}

FieldLight *FldPointLightFindById(s32 id) {
    s32 i;

    for (i = 0; i < gFldPointLights->count; i++) {
        if (gFldPointLights->lights[i].number == id) {
            return &gFldPointLights->lights[i];
        }
    }
    return NULL;
}

FieldLight *FldPointLightAdd(s16 id) {
    PointLightSet *set = gFldPointLights;
    s32 n = set->count++;
    FieldLight *light = &set->lights[n];

    light->number = id;
    light->flags = 0;
    light->intensity[0] = 0.0f;
    return light;
}
