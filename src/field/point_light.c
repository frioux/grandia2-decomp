/*
 * The map's point lights: the list, its changes with the time of day, and
 * lighting models with the lights near them.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"
#include "ninja.h"


typedef struct {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[0x40];
    u8 *unk44;
} S2183D0;

typedef struct {
    s32 used;
    s32 unk4;
    u8 *key;
    u8 data[1];
} S2183D0Entry;

typedef struct  {
    u8 pad0[2];
    u16 flags;
    f32 range0;
    f32 colour0[3];
    f32 pitch;
    f32 yaw;
    f32 range1;
    f32 falloff1;
    f32 colour1[3];
    f32 colour2[4];
    f32 ambient[3];
    f32 fog[3];
    u8 pad58[0x1C];
} S2189B8Setting;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} LightVec4;

/* what a light follows: a model or a model part */
typedef struct {
    u8 pad0[8];
    f32 offset[3];
    u8 pad14[0x1E];
    u16 flags;
    u8 pad34[0x48];
    void *matrix;
} LightTarget;

/* one light of the map; enabled: 1 on, 2 position is in the target's space */
typedef struct {
    s16 id;
    u8 type;
    u8 enabled;
    Vec position;
    Vec direction;
    f32 near;
    f32 far;
    f32 unk24;
    Vec color;
    u8 pad34[8];
    f32 intensity;
    f32 falloff;
    LightTarget *target;
} PointLight;

typedef struct {
    s32 count;
    s32 capacity;
    PointLight lights[1];
} PointLightSet;

/* a light as the view sees it, linked into the list of those reaching a model */
typedef struct LightView {
    s16 active;
    s16 light;
    Vec position;
    Vec offset;
    f32 intensity;
    f32 distance;
    f32 reach;
    Vec color;
    struct LightView *prev;
    struct LightView *next;
} LightView;

/* views[0] is unused, views[1] the sun */
typedef struct {
    s32 unk0;
    LightView views[32];
} LightViewList;

extern Vec gLightSpecThreshold;
extern f32 gLightSpecThresholdY;
extern f32 gLightSpecThresholdZ;
extern Vec gLightSpecOffset;
extern f32 gLightSpecOffsetY;
extern f32 gLightSpecOffsetZ;
extern u8 *ChrModelFindPart(s32, s32);
extern S2183D0Entry *PartTexFind(u8 *);
extern S2183D0Entry *PartTexFindFree(void);
extern PointLightSet *gFldPointLights;
extern LightViewList *gFldLightViewList;
extern void *FieldStaticAlloc32(s32);
extern void LightSetColorDraw(PointLight *, f32, f32, f32);
extern void LightSetDirectionDraw(PointLight *, NJS_VECTOR *);
extern void LightSetDirectionXYZDraw(PointLight *, f32, f32, f32);
extern void LightSetSpotAnglesDraw(PointLight *, f32, f32);
extern void LightSetRangeDraw(PointLight *, f32, f32);
extern void LightSetPositionXYZDraw(PointLight *, f32, f32, f32);
extern u8 *gSaveTimeOfDayPtr;
extern u8 *FldCamConfigGet(void);
extern f32 gFldLightColorB;
extern f32 gFldLightColorR;
extern f32 gFldLightColorG;
extern f32 gFldLightAmbientIntensityCopy;
extern f32 gFldLightAmbientIntensity;
extern f32 gFldLightDiffuseIntensity;
extern u8 gModelPointLightsApplied;
extern LightView *gModelLightList;
extern void MtxLoad(void *);
extern s8 gModelLightDimStep;
extern s16 gModelSpecularLevel;
extern s16 gModelSpecularMode;

void FldPointLightApplyGlobal(void);
void FldPointLightBuildViewList(void);
void FldPointLightApplyEasy(s32 unused);
void FldPointLightApplySimple(s32 mode);
void FldPointLightApplyGa(s32 unused);
void *FldPointLightGet(s32 index);

s32 LightTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirLight(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirLight(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirLight(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirLight(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirLight(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirLight(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointLight(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointLight(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWLight(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleLight(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidLight(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddLight(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubLight(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulLight(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3Light(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyLight(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterLight(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeLight(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossLight(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotLight(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisLight(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 y = in[0];
    f32 z = in[1];
    f32 lengthSq = x * x + z * z;
    f32 scale = InvSqrt(lengthSq);
    f32 angle;

    z *= scale;
    x *= scale;
    sqrtf(lengthSq);
    angle = acosf(-z);
    if (angle < 0.7853981f) {
        *out++ = 0;
        out[0] = y;
        out[1] = -1.0f;
    } else if (angle < 2.3561946f) {
        if (x < 0) {
            *out++ = -1.0f;
        } else {
            *out++ = 1.0f;
        }
        out[0] = y;
        out[1] = 0;
    } else {
        *out++ = 0;
        out[0] = y;
        out[1] = 1.0f;
    }
}

void LightSetSpecThreshold(f32 x, f32 y, f32 z) {
    gLightSpecThreshold.x = x;
    gLightSpecThreshold.y = y;
    gLightSpecThreshold.z = z;
}

void LightGetSpecThreshold(f32 *arg0, f32 *arg1, f32 *arg2) {
    if (arg0 != 0) {
        *arg0 = gLightSpecThreshold.x;
    }
    if (arg1 != 0) {
        *arg1 = gLightSpecThresholdY;
    }
    if (arg2 != 0) {
        *arg2 = gLightSpecThresholdZ;
    }
}

void LightSetSpecOffset(f32 x, f32 y, f32 z) {
    gLightSpecOffset.x = x;
    gLightSpecOffset.y = y;
    gLightSpecOffset.z = z;
}

void LightGetSpecOffset(f32 *arg0, f32 *arg1, f32 *arg2) {
    if (arg0 != 0) {
        *arg0 = gLightSpecOffset.x;
    }
    if (arg1 != 0) {
        *arg1 = gLightSpecOffsetY;
    }
    if (arg2 != 0) {
        *arg2 = gLightSpecOffsetZ;
    }
}

void FldPointLightAttachPart(S2183D0 *arg0, s32 arg1, s32 arg2) {
    u8 *key;
    S2183D0Entry *e;

    if (arg1 != 0) {
        arg0->unk3 |= 2;
        key = ChrModelFindPart(arg1, arg2);
        if (key != 0) {
            e = PartTexFind(key);
            if (e == 0) {
                e = PartTexFindFree();
                e->unk4 = arg1;
                e->key = key;
                e->used++;
            }
            arg0->unk44 = e->data;
        }
    }
}

void FldPointLightInit(void) {
    NJS_VECTOR direction;
    f32 x;
    f32 y;
    f32 z;
    PointLight *light;
    s32 i;

    gFldPointLights = FieldStaticAlloc32(0x1200);
    gFldLightViewList = FieldStaticAlloc32(0x784);
    gFldPointLights->count = 7;
    gFldPointLights->capacity = 0x40;
    light = FldPointLightGet(0);
    light->id = 1;
    light->type = 0;
    light->enabled = 1;
    light->target = NULL;
    LightSetColorDraw(light, 1.0f, 1.0f, 1.0f);
    light->intensity = 0.4f;
    LightSetDirectionXYZDraw(light, 0.0f, -1.0f, 0.0f);
    LightSetPositionXYZDraw(light, 0.0f, 300.0f, 0.0f);
    light->unk24 = 0.0f;
    LightSetColorDraw(light, 1.0f, 1.0f, 1.0f);
    LightSetRangeDraw(light, 400.0f, 1000.0f);
    LightSetSpotAnglesDraw(light, 10.0f, 30.0f);
    light = FldPointLightGet(1);
    light->target = NULL;
    light->enabled = 1;
    light->id = 2;
    light->type = 2;
    LightSetColorDraw(light, 1.0f, 1.0f, 1.0f);
    light->intensity = 0.7f;
    light->unk24 = 0.0f;
    LightSetPositionXYZDraw(light, 0.0f, 300.0f, 0.0f);
    LightSetRangeDraw(light, 400.0f, 1000.0f);
    LightSetSpotAnglesDraw(light, 10.0f, 30.0f);
    x = njSin(-0x6000);
    x *= njCos(0x2000);
    direction.x = x;
    z = njCos(-0x6000);
    z *= njCos(0x2000);
    direction.z = z;
    y = njTan(0x2000);
    direction.y = -y * sqrtf(direction.x * direction.x + direction.z * direction.z);
    LightSetDirectionDraw(light, &direction);
    light->target = NULL;
    LightSetRangeDraw(light, 400.0f, 5000.0f);
    LightSetSpotAnglesDraw(light, 10.0f, 30.0f);
    light = FldPointLightGet(2);
    light->id = 3;
    light->type = 1;
    light->enabled = 1;
    LightSetColorDraw(light, -0.1f, -0.1f, 0.1f);
    light->intensity = 1.0f;
    LightSetDirectionXYZDraw(light, 0.0f, -1.0f, 0.0f);
    LightSetPositionXYZDraw(light, 0.0f, 300.0f, 0.0f);
    LightSetRangeDraw(light, 400.0f, 5000.0f);
    LightSetSpotAnglesDraw(light, 10.0f, 30.0f);
    LightSetColorDraw(light, 1.0f, 1.0f, 1.0f);
    light->unk24 = 0.0f;
    gFldPointLights->count = 0x40;
    for (i = 3; i < gFldPointLights->count; i++) {
        light = FldPointLightGet(i);
        light->id = i + 1;
        light->enabled = 0;
        light->target = NULL;
        light->type = 3;
        LightSetDirectionXYZDraw(light, 0.0f, -1.0f, 0.0f);
        LightSetPositionXYZDraw(light, 0.0f, 300.0f, 0.0f);
        LightSetColorDraw(light, 1.0f, 1.0f, 1.0f);
        LightSetRangeDraw(light, 400.0f, 5000.0f);
        LightSetSpotAnglesDraw(light, 10.0f, 30.0f);
        light->intensity = 0.7f;
    }
    gFldPointLights->count = 7;
    gFldPointLights->lights[1].enabled = 1;
    njCnkSetEasyMultiLight(4);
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

void FldPointLightApplyTime(void) {
    S2189B8Setting *setting;
    S2189B8Setting *base;
    PointLight *light;
    s32 index;
    f32 pitch;
    f32 yaw;
    f32 x;
    f32 y;
    f32 z;
    short new_var; /* matching quirk */
    index = *gSaveTimeOfDayPtr;
    base = *((S2189B8Setting **) (FldCamConfigGet() + 0x4C));
    if (base == 0) {
        return;
    }
    light = FldPointLightGet(0);
    setting = &base[index];
    light->enabled = setting->flags & 1;
    light->intensity = setting->range0;
    light->color.x = setting->colour0[0];
    light->color.y = setting->colour0[1];
    light->color.z = setting->colour0[2];
    pitch = setting->pitch;
    yaw = setting->yaw;
    light = FldPointLightGet(1);
    {
        u64 bits = setting->flags;
        light->enabled = (bits & 2) >> 1;
    }
    x = njSin((s32) ((yaw * 65536.0) / 360.0));
    x = x * njCos((s32) ((pitch * 65536.0) / 360.0));
    z = njCos((s32) ((yaw * 65536.0) / 360.0));
    z = z * njCos((s32) ((pitch * 65536.0) / 360.0));
    y = -njTan((s32) ((pitch * 65536.0) / 360.0)) * sqrtf((x * x) + (z * z));
    light->direction.x = x;
    light->direction.z = z;
    light->direction.y = y;
    light->intensity = setting->range1;
    light->falloff = setting->falloff1;
    light->color.x = setting->colour1[0];
    light->color.y = setting->colour1[1];
    light->color.z = setting->colour1[2];
    light = FldPointLightGet(2);
    new_var = (unsigned long) setting->flags;
    light->enabled = (new_var >> 2) & 1;
    light->intensity = setting->colour2[0];
    light->color.x = setting->colour2[1];
    light->color.y = setting->colour2[2];
    light->color.z = setting->colour2[3];
    SpecSetOffset(setting->fog[0], setting->fog[1], setting->fog[2]);
    LightSetSpecOffset(setting->fog[0], setting->fog[1], setting->fog[2]);
    SpecSetExponent(0);
    SpecSetThreshold(setting->ambient[0], setting->ambient[1], setting->ambient[2]);
    LightSetSpecThreshold(setting->ambient[0], setting->ambient[1], setting->ambient[2]);
}

void FldPointLightSetupRender(void) {
    PointLight *light;
    f32 *q;
    func_002574C8(gFldPointLights->lights[0].color.x * gFldPointLights->lights[0].intensity, gFldPointLights->lights[0].color.y * gFldPointLights->lights[0].intensity, gFldPointLights->lights[0].color.z * gFldPointLights->lights[0].intensity);
    njCnkSetEasyMultiLight(4);
    njCnkSetSimpleMultiLight(4);
    func_0025DC70();
    njCnkSetGaMultiLightNum(4);
    njCnkSetGaMultiExtraColorSwitch(1);
    func_0025E0B8(0);
    q = &gLightSpecOffset.x;
    q++;
    SpecSetOffset(gLightSpecOffset.x, *(q++), *q);
    SpecSetExponent(0);
    q = &gLightSpecThreshold.x;
    q++;
    SpecSetThreshold(gLightSpecThreshold.x, *(q++), *q);
    light = &gFldPointLights->lights[0];
    gFldLightAmbientIntensityCopy = 0.0f;
    {
        f32 g = light->color.x;
        gFldLightColorR = g;
        gFldLightColorG = g;
        gFldLightColorB = g;
    }
    gFldLightAmbientIntensity = 0.0f;
    gFldLightDiffuseIntensity = 0.0f;
    if (light->enabled & 1) {
        gFldLightAmbientIntensity = (gFldLightAmbientIntensityCopy = light->intensity);
        gFldLightAmbientIntensityCopy = light->intensity;
    }
    light = &gFldPointLights->lights[1];
    if (light->enabled & 1) {
        gFldLightDiffuseIntensity = light->intensity;
    }
    gModelPointLightsApplied = 0;
    FldPointLightBuildViewList();
    FldPointLightApplyGlobal();
}

void FldPointLightApplyGlobal(void) {
    LightVec4 v;
    PointLight *src;
    f32 x;
    f32 y;
    f32 z;
    LightView *sun;

    src = &gFldPointLights->lights[1];
    v.x = src->direction.x;
    v.y = src->direction.y;
    v.z = src->direction.z;
    v.w = 0.0f;
    MtxTransformFull(&v, &v);
    y = v.y;
    z = v.z;
    njCnkSetEasyLight(v.x, y, z);
    njCnkSetEasyLightIntensity(gFldLightDiffuseIntensity, gFldLightAmbientIntensity);
    njCnkSetEasyLightColor(gFldLightColorR, gFldLightColorG, gFldLightColorB);
    x = gFldLightColorR * gFldLightAmbientIntensity;
    y = gFldLightColorG * gFldLightAmbientIntensity;
    z = gFldLightColorB * gFldLightAmbientIntensity;
    njCnkSetEasyMultiAmbient(x, y, z);
    njCnkSetSimpleMultiAmbient(x, y, z);
    njCnkSetGaMultiAmbient(x, y, z);
    sun = &gFldLightViewList->views[1];
    njCnkSetEasyMultiLightVector(sun->position.x, sun->position.y, sun->position.z);
    njCnkSetEasyMultiLightColor(1, src->color.x * gFldLightDiffuseIntensity, src->color.y * gFldLightDiffuseIntensity,
                                               src->color.z * gFldLightDiffuseIntensity);
    (*(void (**)(f32, f32, f32))njCnkSetGaMultiLightVectorSlot)(src->direction.x, src->direction.y, src->direction.z);
    njCnkSetGaMultiLightColor(1, src->color.x * gFldLightDiffuseIntensity, src->color.y * gFldLightDiffuseIntensity,
                                               src->color.z * gFldLightDiffuseIntensity);
    src = &gFldPointLights->lights[2];
    if (src->enabled & 1) {
        njCnkSetGaMultiExtraColorSwitch(1);
    } else {
        njCnkSetGaMultiExtraColorSwitch(0);
    }
    njCnkSetGaMultiExtraColor(src->color.x, src->color.y, src->color.z);
    njCnkSetEasyMultiLightMatrices();
    njCnkSetSimpleMultiLightMatrices();
    SpecSetOffset(gLightSpecOffset.x, gLightSpecOffset.y, gLightSpecOffset.z);
    SpecSetThreshold(gLightSpecThreshold.x, gLightSpecThreshold.y, gLightSpecThreshold.z);
    njCnkSetGaMultiLightMatrices();
}

/* fills the view list: the sun and each enabled light, where it is as the view sees it */
void FldPointLightBuildViewList(void) {
    LightVec4 v;
    s32 count;
    s32 i;
    PointLight *src;
    LightView *view;
    PointLight *first;
    LightViewList *list;
    LightTarget *target;

    first = &gFldPointLights->lights[1];
    count = gFldPointLights->count;
    v.x = gFldPointLights->lights[1].direction.x;
    list = gFldLightViewList;
    v.y = gFldPointLights->lights[1].direction.y;
    v.z = gFldPointLights->lights[1].direction.z;
    v.w = 0.0f;
    MtxTransformFull(&v, &v);
    list->views[1].active = 1;
    view = &list->views[1];
    list->views[1].position.x = v.x;
    view->next = NULL;
    view->prev = NULL;
    list->views[1].position.y = v.y;
    list->views[1].position.z = v.z;
    list->views[1].offset.x = v.x;
    list->views[1].offset.y = v.y;
    list->views[1].offset.z = v.z;
    view->intensity = first->intensity;
    view->color.x = first->color.x;
    view->color.y = first->color.y;
    view->color.z = first->color.z;
    for (i = 3; i < count; i++) {
        src = &gFldPointLights->lights[i];
        view = &gFldLightViewList->views[i];
        if (!(src->enabled & 1)) {
            view->active = 0;
            continue;
        }
        target = src->target;
        if (target == 0) {
            v.x = src->position.x;
            v.y = src->position.y;
            v.z = src->position.z;
            v.w = 1.0f;
            MtxTransformFull(&v, &v);
        } else {
            if (src->enabled & 2) {
                v.x = src->position.x;
                v.y = src->position.y;
                v.z = src->position.z;
                v.w = 1.0f;
                (*(void (**)(void))njPushMatrixExSlot)();
                MtxLoad(src->target);
                MtxTransformFull(&v, &v);
                njPopMatrixEx();
            } else if (target->flags & 0x80) {
                (*(void (**)(void))njPushMatrixExSlot)();
                MtxLoad(target->matrix);
                v.x = src->position.x + target->offset[0];
                v.y = src->position.y + target->offset[1];
                v.z = src->position.z + target->offset[2];
                v.w = 1.0f;
                MtxTransformFull(&v, &v);
                njPopMatrixEx();
            } else {
                v.x = src->position.x + target->offset[0];
                v.y = src->position.y + target->offset[1];
                v.z = src->position.z + target->offset[2];
                v.w = 1.0f;
                MtxTransformFull(&v, &v);
            }
        }
        view->active = 1;
        view->position.x = v.x;
        view->next = NULL;
        view->prev = NULL;
        view->position.y = v.y;
        view->position.z = v.z;
        view->intensity = src->intensity;
        view->color.x = src->color.x;
        view->color.y = src->color.y;
        view->color.z = src->color.z;
    }
    gModelLightList = NULL;
}

/* links the lights that reach a point into gModelLightList, nearest first, and counts them */
s32 FldPointLightCollect(f32 *at, f32 extra) {
    f32 center[8];
    LightView *node;
    LightView *other;
    f32 *p;
    PointLight *body;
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
        dx = p[0] - node->position.x;
        dy = p[1] - node->position.y;
        dz = p[2] - node->position.z;
        d2 = dx * dx + dy * dy + dz * dz;
        reach = body->far + extra;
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
        radius = body->near;
        node->light = i;
        node->distance = d2;
        node->reach = radius * radius;
        node->offset.x = dx * len;
        node->offset.y = dy * len;
        node->offset.z = dz * len;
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
    PointLight *light;
    PointLightSet *set;
    LightViewList *camera;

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
        r = camera->views[1].color.x;
        g = camera->views[1].color.y;
        b = camera->views[1].color.z;
        njCnkSetEasyMultiLightColor(1, r * scale, g * scale, b * scale);
        njCnkSetEasyMultiLightVector(camera->views[1].position.x, camera->views[1].position.y, camera->views[1].position.z);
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
        njCnkSetEasyLight(gFldLightViewList->views[1].position.x, gFldLightViewList->views[1].position.y, gFldLightViewList->views[1].position.z);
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

void FldPointLightApplyToModel(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = arg0 & 6;
    if (temp_s0 == 0) {
        FldPointLightApplyEasy(arg1);
    }
    if (temp_s0 == 2) {
        FldPointLightApplySimple(arg1);
    }
    if (temp_s0 == 4) {
        FldPointLightApplyGa(arg1);
    }
}

void FldPointLightApplyEasy(s32 unused) {
    f32 scale;
    s32 matrix;
    s32 count;
    LightView *item;
    scale = gFldLightDiffuseIntensity * ((4 - gModelLightDimStep) * 0.25f);
    if (gModelLightList == 0) {
        f32 *v;
        njCnkSetEasyLightIntensity(scale + (gModelSpecularLevel * 0.333f), gFldLightAmbientIntensity);
        njCnkSetEasyLight(gFldLightViewList->views[1].position.x, gFldLightViewList->views[1].position.y, gFldLightViewList->views[1].position.z);
        if (0.0f < gFldLightDiffuseIntensity) {
            v = &gFldPointLights->lights[1].color.x;
        } else {
            v = &gFldPointLights->lights[0].color.x;
        }
        {
            f32 x = *(v++);
            f32 y = *(v++);
            njCnkSetEasyLightColor(x, y, *v);
        }
        return;
    }
    njPushMatrixEx();
    count = 1;
    njUnitMatrix(0);
    {
        LightViewList *camera;
        camera = gFldLightViewList;
        njCnkSetEasyMultiLightColor(1, scale * gFldPointLights->lights[1].color.x, scale * gFldPointLights->lights[1].color.y, scale * gFldPointLights->lights[1].color.z);
        njCnkSetEasyMultiLightVector(camera->views[1].position.x, camera->views[1].position.y, camera->views[1].position.z);
    }
    njCnkSetEasyMultiLightSwitch(1, 1);
    if (gModelLightList != 0) {
        item = gModelLightList;
        matrix = 2;
        do {
            PointLight *light = &gFldPointLights->lights[item->light];
            count++;
            njCnkSetEasyMultiLightPoint(matrix, item->position.x, item->position.y, item->position.z);
            njCnkSetEasyMultiLightRange(matrix, light->near, light->far);
            njCnkSetEasyMultiLightColor(matrix, item->color.x * item->intensity, item->color.y * item->intensity, item->color.z * item->intensity);
            njCnkSetEasyMultiLightSwitch(matrix, 1);
            item = item->next;
            matrix++;
            if (matrix >= 5) {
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
    PointLight *light;

    scale = gFldLightDiffuseIntensity * ((4 - gModelLightDimStep) * 0.25f);
    if (mode != 2) {
        njCnkSetSimpleLightIntensity(scale, gFldLightAmbientIntensity);
        item = gModelLightList;
        if (item == NULL) {
            njCnkSetSimpleLightIntensity(scale + gModelSpecularLevel * 0.333f, gFldLightAmbientIntensity);
            item = &gFldLightViewList->views[1];
            njCnkSetSimpleLight(item->position.x, item->position.y, item->position.z);
            njCnkSetSimpleLightColor(gFldPointLights->lights[1].color.x, gFldPointLights->lights[1].color.y,
                                     gFldPointLights->lights[1].color.z);
        } else {
            near = item->distance;
            far = item->reach;
            njCnkSetSimpleLight(item->offset.x, item->offset.y, item->offset.z);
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
        sun = gFldLightViewList->views;
        sun++;
        (*(void (**)(s32, f32, f32, f32)) njCnkSetSimpleMultiLightColorSlot)(
            1, scale * gFldPointLights->lights[1].color.x, scale * gFldPointLights->lights[1].color.y,
            scale * gFldPointLights->lights[1].color.z);
        (*(void (**)(f32, f32, f32)) njCnkSetSimpleMultiLightVectorSlot)(sun->position.x, sun->position.y,
                                                                         sun->position.z);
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

void FldPointLightApplyGa(s32 unused) {
    LightView *node;
    PointLightSet *set;
    PointLight *light;
    f32 scale;
    s32 sunOn;
    s32 i;
    njCnkSetGaMultiLightSwitch(0, 0);
    set = gFldPointLights;
    sunOn = set->lights[1].enabled & 1;
    scale = gFldLightDiffuseIntensity * ((4 - gModelLightDimStep) * 0.25f);
    njCnkSetGaMultiLightColor(1, scale * set->lights[1].color.x, scale * set->lights[1].color.y, scale * set->lights[1].color.y);
    if (gModelSpecularLevel != 0) {
        njCnkSetGaMultiLightSpecular(1, 1);
        njCnkSetGaMultiLightSpecularIntensity(1, gModelSpecularLevel * 0.333f);
        njCnkSetGaMultiLightAlpha(1, 1.0f);
        SpecSetExponent(gModelSpecularMode);
    } else {
        njCnkSetGaMultiLightSpecular(1, 0);
    }
    if (gModelLightList != 0) {
        node = gModelLightList;
        for (i = 2; i < 5 && node != 0; i++) {
            light = &gFldPointLights->lights[node->light];
            njCnkSetGaMultiLightSwitch(i, 1);
            njCnkSetGaMultiLightPoint(i, node->position.x, node->position.y, node->position.z);
            njCnkSetGaMultiLightRange(i, light->near, light->far);
            njCnkSetGaMultiLightColor(i, node->intensity * node->color.x, node->intensity * node->color.y, node->intensity * node->color.z);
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
    (*((s32 (**)(void)) njPopMatrixExSlot))();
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

void *FldPointLightGet(s32 index) {
    if ((index >= gFldPointLights->count) || (index < 0)) {
        return NULL;
    }
    return &gFldPointLights->lights[index];
}

PointLight *FldPointLightFindById(s32 id) {
    s32 i;

    for (i = 0; i < gFldPointLights->count; i++) {
        if (gFldPointLights->lights[i].id == id) {
            return &gFldPointLights->lights[i];
        }
    }
    return NULL;
}

PointLight *FldPointLightAdd(s16 id) {
    PointLightSet *set = gFldPointLights;
    s32 n = set->count++;
    PointLight *light = &set->lights[n];

    light->id = id;
    light->enabled = 0;
    light->intensity = 0.0f;
    return light;
}
