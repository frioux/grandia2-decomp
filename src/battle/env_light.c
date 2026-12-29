/* The lights of the battle: the sun, the ground light and sixteen point lights, which of them what is drawn next gets, and the darkening of the field; with the debug menu's page for them. */
#pragma cc 991111-01
#include "common.h"
#include "slots.h"
#include "btl_env.h"
#include "btl_pad.h"
#include "btl_camera.h"
#include "btl_unit.h"
#include "btl_draw.h"

/* Keeps the three nearest lights: number `i` at a distance of `value`. */
#define KEEP(value) \
    for (k = 0; k < 3; k++) { \
        if (value < distance[k]) { \
            if (k < 2) { \
                nearest[2] = nearest[1]; \
                distance[2] = distance[1]; \
            } \
            if (k == 0) { \
                nearest[1] = nearest[0]; \
                distance[1] = distance[0]; \
            } \
            nearest[k] = i; \
            distance[k] = value; \
            break; \
        } \
    }
#define PRINT ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)
#define RENDER_STATE ((s32 (*)(s32, s32)) *(s32 *)njColorBlendingModeSlot)

typedef struct {
    s64 a, b;
} __attribute__((packed)) Colour00123770;

extern s32 BtlAreaTargetMask(Actor *);
extern s32 btlDebugCursor;
extern s32 btlDebugUnit;
extern s32 btlDebugColumn;
extern u8 btlFxTexList[];
extern char dbgLightMarkAnim[];
extern char dbgEnvLightPageDebugUnitText[];
extern char dbgEnvLightPageLine1Text[];
extern char dbgEnvLightPageLine2Text[];
extern char dbgEnvLightPageLine3Text[];
extern char dbgEnvLightPageLevelText[];
extern char dbgEnvLightPageColorIntensityText[];
extern char dbgEnvLightPageColorRText[];
extern char dbgEnvLightPageColorGText[];
extern char dbgEnvLightPageColorBText[];
extern char dbgEnvLightPagePositionXText[];
extern char dbgEnvLightPagePositionYText[];
extern char dbgEnvLightPagePositionZText[];
extern char dbgEnvLightPageNearRangeText[];
extern char dbgEnvLightPageFarRangeText[];
extern char dbgEnvLightPageLine4Text[];
extern char dbgEnvLightPageCursorMarkText[];
extern char dbgEnvLightPageLine5Text[];
extern char dbgEnvLightPageDimText[];
extern char dbgEnvLightPageLine6Text[];
extern char dbgEnvLightPageXText[];
extern char dbgEnvLightPageYText[];
extern char dbgEnvLightPageZText[];
extern char dbgEnvLightPageTitleText[];
extern void DbgBtlPrintCursor(s32, s32);
extern void DbgBtlPrintOnOff(s16, s32, s32);

/* Sets the battle's light up from the stage's, and the matrix that flattens
 * things into their shadows on the ground. */
void EnvLightReset(void) {
    const StageParam *view = &envStageParam;
    EnvLight *light = &btlLight;
    PointLight *point;
    s32 i;
    light->groundLevel = 0.0f;
    light->level = 1.0f;
    light->dim = 1.0f;
    light->ground.r = 1.0f;
    light->ground.g = 1.0f;
    light->ambient = view->ambient;
    light->sun.intensity = view->sun.intensity;
    light->sun.r = view->sun.r;
    light->sun.g = view->sun.g;
    light->sun.b = view->sun.b;
    light->ground.intensity = 0.5f;
    light->ground.b = 1.0f;
    light->sunPosition.x = view->sunPosition.x;
    light->sunPosition.y = view->sunPosition.y;
    light->sunPosition.z = view->sunPosition.z;
    light->direction.x = envShadowLightDir.x = view->direction.x;
    light->direction.y = envShadowLightDir.y = view->direction.y;
    light->direction.z = envShadowLightDir.z = view->direction.z;
    njUnitVector(&light->direction);
    for (i = 0, point = light->points; i < POINT_LIGHTS; i++) {
        point->flags = 0;
        point++;
    }
    btlLightFade.value = 1.0f;
    btlLightFade.step = 0.0f;
    btlLightSlotCount = 0;
    envShadowMatrix[0] = 1.0f;
    envShadowMatrix[4] = -btlLight.direction.x / btlLight.direction.y;
    envShadowMatrix[8] = 0.0f;
    envShadowMatrix[12] = 0.01f;
    envShadowMatrix[1] = 0.0f;
    envShadowMatrix[5] = 0.0f;
    envShadowMatrix[9] = 0.0f;
    envShadowMatrix[13] = 0.01f;
    envShadowMatrix[2] = 0.0f;
    envShadowMatrix[6] = -btlLight.direction.z / btlLight.direction.y;
    envShadowMatrix[10] = 1.0f;
    envShadowMatrix[14] = 0.01f;
    envShadowMatrix[3] = 0.0f;
    envShadowMatrix[7] = 0.0f;
    envShadowMatrix[11] = 0.0f;
    envShadowMatrix[15] = 1.0f;
    ((void (*)(void)) *(s32 *)func_0025DC70Slot)();
    ((void (*)(s32)) *(s32 *)func_0025DD50Slot)(1);
    ((void (*)(f32)) *(s32 *)LightSetCalcThresholdSlot)(10000.0f);
}

/* Takes a free point light; -1 when there is none. */
s32 EnvLightAlloc(s32 flags) {
    PointLight *light = btlLightSlots;
    s32 i = 0;

    while (i < POINT_LIGHTS && (light->flags & LIGHT_USED)) {
        i++;
        light++;
    }
    if (i >= POINT_LIGHTS) {
        return -1;
    }
    light->flags = flags | LIGHT_USED;
    btlLightSlotCount++;
    light->color.intensity = light->color.r = light->color.g = light->color.b = light->nearRange = 0.0f;
    light->level = 0.0f;
    light->nearRange = 0.0f; /* stored twice: without it the stores are ordered otherwise */
    light->farRange = 1024.0f;
    return i;
}

void EnvLightFree(s32 index) {
    if (index >= 0) {
        if (btlLight.points[index].flags & LIGHT_USED) {
            btlLightSlotCount--;
            if (btlLightSlotCount < 0) {
                btlLightSlotCount = 0;
            }
        }
        btlLight.points[index].flags = 0;
    }
}

/* The sun's colour, `amount` of the way from the stage's to the one given. */
void EnvLightBlendColor(f32 intensity, f32 r, f32 g, f32 b, f32 amount) {
    f32 *color = &btlLight.sun.intensity;

    *color++ = intensity * amount + envStageParam.sun.intensity * (1.0f - amount);
    *color++ = r * amount + envStageParam.sun.r * (1.0f - amount);
    *color++ = g * amount + envStageParam.sun.g * (1.0f - amount);
    *color = b * amount + envStageParam.sun.b * (1.0f - amount);
}

/* Where the sun shines from, the same way, and the slant of the shadows. */
void EnvLightBlendDirection(f32 x, f32 y, f32 z, f32 amount) {
    NJS_VECTOR given;
    NJS_VECTOR stage;

    given.x = x;
    given.y = y;
    given.z = z;
    stage.x = envStageParam.direction.x;
    stage.y = envStageParam.direction.y;
    stage.z = envStageParam.direction.z;
    njUnitVector(&given);
    njUnitVector(&stage);
    envShadowLightDir.x = btlLight.direction.x = given.x * amount + stage.x * (1.0f - amount);
    envShadowLightDir.y = btlLight.direction.y = given.y * amount + stage.y * (1.0f - amount);
    envShadowLightDir.z = btlLight.direction.z = given.z * amount + stage.z * (1.0f - amount);
    envShadowMatrix[4] = -envShadowLightDir.x / envShadowLightDir.y;
    envShadowMatrix[6] = -envShadowLightDir.z / envShadowLightDir.y;
}

/* The ambient share, the same way. */
void EnvLightBlendIntensity(f32 ambient, f32 amount) {
    btlLight.ambient = ambient * amount + envStageParam.ambient * (1.0f - amount);
}

/* Here and below, the light after the last point light is the sun. */
void EnvLightSetPosition(s32 index, f32 x, f32 y, f32 z) {
    f32 *position;

    if (index >= 0) {
        if (index < POINT_LIGHTS) {
            position = &btlLight.points[index].position.x;
        } else {
            position = &btlLight.sunPosition.x;
        }
        *position++ = x;
        *position++ = y;
        *position = z;
    }
}

void EnvLightSetIntensity(s32 index, f32 level) {
    if (index >= 0) {
        if (level < 0.0f) {
            level = 0.0f;
        } else if (level > 1.0f) {
            level = 1.0f;
        }
        if (index < POINT_LIGHTS) {
            btlLight.points[index].level = level;
        } else {
            btlLight.level = level;
        }
    }
}

void EnvLightSetColor(s32 index, f32 intensity, f32 r, f32 g, f32 b) {
    f32 *color;

    if (index >= 0) {
        if (index < POINT_LIGHTS) {
            color = &btlLight.points[index].color.intensity;
        } else {
            color = &btlLight.sun.intensity;
        }
        *color++ = intensity;
        *color++ = r;
        *color++ = g;
        *color = b;
    }
}

void EnvLightSetRange(s32 index, f32 nearRange, f32 farRange) {
    if (index >= 0) {
        f32 *range = &btlLight.points[index].nearRange;

        range[0] = nearRange;
        range[1] = farRange;
    }
}

/* Hands the sun to the renderer; mode 1 is for who stays lit when the field is
 * darkened. */
void DrawViewSet(s32 mode) {
    f32 out[3];

    njCnkSetEasyLightColor(btlLight.sun.r, btlLight.sun.g, btlLight.sun.b);
    if (mode == 1) {
        njCnkSetEasyLightIntensity(btlLight.sun.intensity * btlLight.level, btlLight.ambient);
    } else {
        njCnkSetEasyLightIntensity(btlLight.sun.intensity * btlLight.level * btlLightFade.value, btlLight.ambient);
    }
    njCalcVector(0, &btlLight.direction, out);
    njCnkSetEasyLight(out[0], out[1], out[2]);
}

/* DrawViewSet for a unit that glows by some amount. */
void DrawViewSetBlend(s32 mode, f32 amount) {
    f32 out[3];
    f32 ambient;

    njCnkSetEasyLightColor(btlLight.sun.r, btlLight.sun.g, btlLight.sun.b);
    ambient = (2.0f - btlLight.ambient) * amount + btlLight.ambient;
    if (mode == 1) {
        njCnkSetEasyLightIntensity(btlLight.sun.intensity * btlLight.level, ambient);
    } else {
        njCnkSetEasyLightIntensity(btlLight.sun.intensity * btlLight.level * btlLightFade.value, ambient);
    }
    njCalcVector(0, &btlLight.direction, out);
    njCnkSetEasyLight(out[0], out[1], out[2]);
}

/* Sets the scene light, the ambient light and the nearest three points. */
void EnvLightApplyForObject(s32 mode, f32 amount) {
    EnvLight *light;
    PointLight *point;
    f32 r;
    f32 g;
    f32 b;
    s32 i;
    s32 slot;

    if (btlLightPicked.index[2] != NO_LIGHT) {
        njCnkSetEasyMultiLight(4);
    } else if (btlLightPicked.index[1] != btlLightPicked.index[2]) {
        njCnkSetEasyMultiLight(3);
    } else if (btlLightPicked.index[0] != btlLightPicked.index[1]) {
        njCnkSetEasyMultiLight(2);
    } else {
        njCnkSetEasyMultiLight(1);
    }
    light = &btlLight;
    if ((light->level > 0.0f) && (light->sun.intensity > 0.0f)) {
        if (mode == 1) {
            njCnkSetEasyMultiLightColor(1,
                                        ((light->sun.r * light->sun.intensity) * light->level) * (1.0f - btlLightPicked.own.intensity),
                                        ((light->sun.g * light->sun.intensity) * light->level) * (1.0f - btlLightPicked.own.intensity),
                                        ((light->sun.b * light->sun.intensity) * light->level) * (1.0f - btlLightPicked.own.intensity));
        } else {
            njCnkSetEasyMultiLightColor(1,
                                        (((light->sun.r * light->sun.intensity) * light->level) * (1.0f - btlLightPicked.own.intensity)) * btlLightFade.value,
                                        (((light->sun.g * light->sun.intensity) * light->level) * (1.0f - btlLightPicked.own.intensity)) * btlLightFade.value,
                                        (((light->sun.b * light->sun.intensity) * light->level) * (1.0f - btlLightPicked.own.intensity)) * btlLightFade.value);
        }
        njCnkSetEasyMultiLightVector(light->direction.x, light->direction.y, light->direction.z);
        njCnkSetEasyMultiLightSwitch(1, 1);
    } else {
        njCnkSetEasyMultiLightSwitch(1, 0);
    }
    r = ((light->sun.r * light->ambient) * (1.0f - btlLightPicked.own.intensity)) + (btlLightPicked.own.r * btlLightPicked.own.intensity);
    g = ((light->sun.g * light->ambient) * (1.0f - btlLightPicked.own.intensity)) + (btlLightPicked.own.g * btlLightPicked.own.intensity);
    b = ((light->sun.b * light->ambient) * (1.0f - btlLightPicked.own.intensity)) + (btlLightPicked.own.b * btlLightPicked.own.intensity);
    njCnkSetEasyMultiAmbient(((2.0f - r) * amount) + r,
                                ((2.0f - g) * amount) + g,
                                ((2.0f - b) * amount) + b);
    for (i = 0; i < 3; i++) {
        if (i == 0) {
            if (btlLightPicked.index[0] == NO_LIGHT) {
                break;
            }
            point = &btlLightSlots[btlLightPicked.index[0]];
            slot = 2;
        } else if (i == 1) {
            if (btlLightPicked.index[1] == NO_LIGHT) {
                break;
            }
            point = &btlLightSlots[btlLightPicked.index[1]];
            slot = 3;
        } else {
            if (btlLightPicked.index[2] == NO_LIGHT) {
                break;
            }
            point = &btlLightSlots[btlLightPicked.index[2]];
            slot = 4;
        }
        njCnkSetEasyMultiLightColor(slot,
                                    ((point->color.r * point->color.intensity) * point->level) * (1.0f - btlLightPicked.own.intensity),
                                    ((point->color.g * point->color.intensity) * point->level) * (1.0f - btlLightPicked.own.intensity),
                                    ((point->color.b * point->color.intensity) * point->level) * (1.0f - btlLightPicked.own.intensity));
        njCnkSetEasyMultiLightPoint(slot, point->position.x, point->position.y, point->position.z);
        njCnkSetEasyMultiLightRange(slot, point->nearRange, point->farRange);
        njCnkSetEasyMultiLightSwitch(slot, 1);
    }
    njCnkSetEasyMultiLightMatrices();
}

static inline s32 Skip(Actor *object) {
    s32 bit = 0;

    if (object != NULL) {
        bit = 1 << object->index;
    }
    return bit;
}

/* Picks the points nearest `at` for drawing `object`; returns whether to draw lit. */
s32 EnvLightPickNearest(NJS_VECTOR *at, Actor *object) {
    s32 nearest[3];
    f32 distance[3];
    PointLight *point;
    f32 away;
    s32 i;
    s32 j;
    s32 k;

    if (object != NULL && object->light[0] > 0.0f) {
        btlLightPicked.own.intensity = object->light[0];
        btlLightPicked.own.r = object->light[1];
        btlLightPicked.own.g = object->light[2];
        btlLightPicked.own.b = object->light[3];
    } else if (btlLightSlotCount == 0) {
        if (object == NULL) {
            return 0;
        }
        if (object->visible & UNIT_STAYS_LIT) {
            DrawViewSetBlend(1, btlUnitBlend[object->index]);
        } else if (0.0f < btlUnitBlend[object->index]) {
            DrawViewSetBlend(0, btlUnitBlend[object->index]);
        }
        return 0;
    } else {
        btlLightPicked.own.intensity = btlLightPicked.own.r = btlLightPicked.own.g = btlLightPicked.own.b = 0.0f;
    }
    {
        s32 *n = nearest;
        f32 *d = distance;

        for (j = 0; j < 3; j++) {
            *n++ = NO_LIGHT;
            *d++ = 99999.9f;
        }
    }
    for (i = 0, point = btlLightSlots; i < POINT_LIGHTS; i++, point++) {
        if ((point->flags & LIGHT_USED) && !(point->flags & Skip(object))) {
            away = njDistanceP2P(at, &point->position.x);
            if (away < point->farRange && point->level > 0.0f && point->color.intensity > 0.0f) {
                KEEP(away);
            }
        }
    }
    btlLightPicked.index[0] = nearest[0];
    btlLightPicked.index[1] = nearest[1];
    btlLightPicked.index[2] = nearest[2];
    if (nearest[0] == NO_LIGHT) {
        if (object != NULL) {
            if (object->light[0] <= 0.0f) {
                if (object->visible & UNIT_STAYS_LIT) {
                    DrawViewSetBlend(1, btlUnitBlend[object->index]);
                } else if (0.0f < btlUnitBlend[object->index]) {
                    DrawViewSetBlend(0, btlUnitBlend[object->index]);
                }
                return 0;
            }
        } else {
            return 0;
        }
    }
    if (object != NULL) {
        if (object->visible & UNIT_STAYS_LIT) {
            EnvLightApplyForObject(1, btlUnitBlend[object->index]);
        } else {
            EnvLightApplyForObject(0, btlUnitBlend[object->index]);
        }
    } else {
        EnvLightApplyForObject(0, 0.0f);
    }
    return 1;
none:
    return 0;
}

void EnvLightSetWhite(void) {
    EnvLight *c = &btlLight;
    NJS_VECTOR v;

    njCnkSetEasyLightColor(1.0f, 1.0f, 1.0f);
    njCnkSetEasyLightIntensity(0.0f, c->dim);
    (*(s32 (**)(s32, NJS_VECTOR *, NJS_VECTOR *))njCalcVectorSlot)(0, &c->direction, &v);
    njCnkSetEasyLight(v.x, v.y, v.z);
}

/* Hands the ambient light and up to three points to the renderer. */
void EnvLightApplyPicked(void) {
    EnvLight *light;
    PointLight *points;
    PointLight *point;
    s32 slot;
    s32 i;
    s32 n;
    f32 r;
    f32 g;
    f32 b;

    if (btlLightPicked.index[2] != NO_LIGHT) {
        njCnkSetEasyMultiLight(4);
    } else if (btlLightPicked.index[1] != btlLightPicked.index[2]) {
        njCnkSetEasyMultiLight(3);
    } else if (btlLightPicked.index[0] != btlLightPicked.index[1]) {
        njCnkSetEasyMultiLight(2);
    } else {
        njCnkSetEasyMultiLight(1);
    }
    light = &btlLight;
    points = light->points;
    njCnkSetEasyMultiLightSwitch(1, 0);
    r = light->ground.r;
    g = light->ground.g;
    b = light->ground.b;
    njCnkSetEasyMultiAmbient(r * light->dim, g * light->dim, b * light->dim);
    for (i = 0; i < 3; i++) {
        if (i == 0) {
            if (btlLightPicked.index[0] == NO_LIGHT) {
                break;
            }
            slot = 2;
            point = &points[btlLightPicked.index[0]];
        } else if (i == 1) {
            if (btlLightPicked.index[1] == NO_LIGHT) {
                break;
            }
            slot = 3;
            point = &points[btlLightPicked.index[1]];
        } else {
            if (btlLightPicked.index[2] == NO_LIGHT) {
                break;
            }
            slot = 4;
            point = &points[btlLightPicked.index[2]];
        }
        njCnkSetEasyMultiLightColor(slot, point->color.r * point->color.intensity * point->level,
                                                   point->color.g * point->color.intensity * point->level,
                                                   point->color.b * point->color.intensity * point->level);
        njCnkSetEasyMultiLightPoint(slot, point->position.x, point->position.y, point->position.z);
        njCnkSetEasyMultiLightRange(slot, point->nearRange, point->farRange);
        njCnkSetEasyMultiLightSwitch(slot, 1);
    }
    njCnkSetEasyMultiLightMatrices();
}

/* The same as EnvLightApplyPicked for the other renderer, at half the points. */
void EnvLightApplyPickedGa(void) {
    EnvLight *light;
    PointLight *points;
    PointLight *point;
    s32 slot;
    s32 i;
    s32 n;
    f32 r;
    f32 g;
    f32 b;

    func_0025DC70();
    if (btlLightPicked.index[2] != NO_LIGHT) {
        njCnkSetGaMultiLightNum(4);
    } else if (btlLightPicked.index[1] != btlLightPicked.index[2]) {
        njCnkSetGaMultiLightNum(3);
    } else if (btlLightPicked.index[0] != btlLightPicked.index[1]) {
        njCnkSetGaMultiLightNum(2);
    } else {
        njCnkSetGaMultiLightNum(1);
    }
    light = &btlLight;
    points = light->points;
    njCnkSetGaMultiLightSwitch(1, 0);
    r = light->ground.r;
    g = light->ground.g;
    b = light->ground.b;
    njCnkSetGaMultiAmbient(r * light->ground.intensity * light->dim, g * light->ground.intensity * light->dim, b * light->ground.intensity * light->dim);
    for (i = 0; i < 3; i++) {
        if (i == 0) {
            if (btlLightPicked.index[0] == NO_LIGHT) {
                break;
            }
            slot = 2;
            point = &points[btlLightPicked.index[0]];
        } else if (i == 1) {
            if (btlLightPicked.index[1] == NO_LIGHT) {
                break;
            }
            slot = 3;
            point = &points[btlLightPicked.index[1]];
        } else {
            if (btlLightPicked.index[2] == NO_LIGHT) {
                break;
            }
            slot = 4;
            point = &points[btlLightPicked.index[2]];
        }
        njCnkSetGaMultiLightColor(slot, point->color.r * point->color.intensity * point->level * 0.5f,
                                                   point->color.g * point->color.intensity * point->level * 0.5f,
                                                   point->color.b * point->color.intensity * point->level * 0.5f);
        njCnkSetGaMultiLightPoint(slot, point->position.x, point->position.y, point->position.z);
        njCnkSetGaMultiLightRange(slot, point->nearRange, point->farRange);
        njCnkSetGaMultiLightSpecular(slot, 0);
        njCnkSetGaMultiLightSwitch(slot, 1);
    }
    njCnkSetGaMultiExtraColorSwitch(0);
    func_0025E0B8(0);
    njCnkSetGaMultiLightMatrices();
}

/* Picks the points that reach into a box on the ground. */
s32 EnvLightPickForBox(StageBox *box) {
    s32 nearest[3];
    f32 distance[3];
    PointLight *point;
    f32 reach;
    s32 i;
    s32 j;
    s32 k;
    s32 hit;

    if (btlLightSlotCount <= 0) {
        return 0;
    }
    {
        s32 *n = nearest;
        f32 *d = distance;

        for (j = 0; j < 3; j++) {
            *n++ = NO_LIGHT;
            *d++ = 99999.9f;
        }
    }
    for (i = 0, point = btlLightSlots; i < POINT_LIGHTS; i++, point++) {
        if ((point->flags & (LIGHT_USED | LIGHT_STAGE)) == (LIGHT_USED | LIGHT_STAGE) && point->level > 0.0f && point->color.intensity > 0.0f) {
            hit = 0;
            reach = njSqrt(point->farRange * point->farRange - point->position.y * point->position.y);
            if (box->x0 <= point->position.x && point->position.x <= box->x1) {
                if (box->z0 - reach <= point->position.z && point->position.z <= box->z1 + reach) {
                    hit = 1;
                }
            } else if (point->position.z >= box->z0 && point->position.z <= box->z1) {
                if (box->x0 - reach <= point->position.x && point->position.x <= box->x1 + reach) {
                    hit = 1;
                }
            } else if (njSqrt((point->position.x - box->x0) * (point->position.x - box->x0) +
                            (point->position.z - box->z0) * (point->position.z - box->z0)) < reach ||
                       njSqrt((point->position.x - box->x0) * (point->position.x - box->x0) +
                            (point->position.z - box->z1) * (point->position.z - box->z1)) < reach ||
                       njSqrt((point->position.x - box->x1) * (point->position.x - box->x1) +
                            (point->position.z - box->z1) * (point->position.z - box->z1)) < reach ||
                       njSqrt((point->position.x - box->x1) * (point->position.x - box->x1) +
                            (point->position.z - box->z0) * (point->position.z - box->z0)) < reach) {
                hit = 1;
            }
            if (hit == 1) {
                KEEP(point->position.y);
            }
        }
    }
    btlLightPicked.index[0] = nearest[0];
    btlLightPicked.index[1] = nearest[1];
    btlLightPicked.index[2] = nearest[2];
    if (nearest[0] == NO_LIGHT) {
        return 0;
    }
    EnvLightApplyPicked();
    return 1;
}

/* The same, keeping the points already picked unless they have faded out. */
s32 EnvLightPickForBoxGa(StageBox *box) {
    s32 nearest[3];
    f32 distance[3];
    PointLight *point;
    f32 reach;
    s32 i;
    s32 j;
    s32 k;
    s32 hit;

    if (btlLightSlotCount > 0) {
        {
            s32 *n = nearest;
            f32 *d = distance;

            for (j = 0; j < 3; j++) {
                *n++ = NO_LIGHT;
                *d++ = 99999.9f;
            }
        }
        for (i = 0, point = btlLightSlots; i < POINT_LIGHTS; i++, point++) {
            if ((point->flags & (LIGHT_USED | LIGHT_STAGE)) == (LIGHT_USED | LIGHT_STAGE) && point->level > 0.0f && point->color.intensity > 0.0f) {
                hit = 0;
                reach = njSqrt(point->farRange * point->farRange - point->position.y * point->position.y);
                if (box->x0 <= point->position.x && point->position.x <= box->x1) {
                    if (box->z0 - reach <= point->position.z && point->position.z <= box->z1 + reach) {
                        hit = 1;
                    }
                } else if (point->position.z >= box->z0 && point->position.z <= box->z1) {
                    if (box->x0 - reach <= point->position.x && point->position.x <= box->x1 + reach) {
                        hit = 1;
                    }
                } else if (njSqrt((point->position.x - box->x0) * (point->position.x - box->x0) +
                                (point->position.z - box->z0) * (point->position.z - box->z0)) < reach ||
                           njSqrt((point->position.x - box->x0) * (point->position.x - box->x0) +
                                (point->position.z - box->z1) * (point->position.z - box->z1)) < reach ||
                           njSqrt((point->position.x - box->x1) * (point->position.x - box->x1) +
                                (point->position.z - box->z1) * (point->position.z - box->z1)) < reach ||
                           njSqrt((point->position.x - box->x1) * (point->position.x - box->x1) +
                                (point->position.z - box->z0) * (point->position.z - box->z0)) < reach) {
                    hit = 1;
                }
                if (hit == 1) {
                    KEEP(point->position.y);
                }
            }
        }
        btlLightPicked.index[0] = nearest[0];
        btlLightPicked.index[1] = nearest[1];
        btlLightPicked.index[2] = nearest[2];
    } else if (1.0f <= btlLightFade.value) {
        return 0;
    }
    if (btlLightPicked.index[0] == NO_LIGHT && 1.0f <= btlLightFade.value) {
        return 0;
    }
    EnvLightApplyPickedGa();
    return 1;
}

/* Tests whether a point of the ground is inside a turned rectangle that is
 * widened by `margin`. */
s32 UtilPointInTurnedRect(StageArea *area, NJS_VECTOR *point, f32 margin) {
    f32 local[4];
    f32 out[4];
    f32 box[8];

    box[0] = area->box.x0 - margin;
    box[1] = area->box.z0 - margin;
    box[4] = area->box.x1 + margin;
    box[5] = area->box.z1 + margin;
    ((s32 (*)(void)) *(s32 *)njPushMatrixExSlot)();
    ((void (*)(s32)) *(s32 *)njUnitMatrixSlot)(0);
    ((void (*)(s32, s32)) *(s32 *)njRotateYSlot)(0, -area->angle);
    local[0] = point->x - area->x;
    local[2] = point->z - area->z;
    ((void (*)(s32, f32 *, f32 *)) *(s32 *)njCalcPointSlot)(0, local, out);
    ((s32 (*)(void)) *(s32 *)njPopMatrixExSlot)();
    return out[0] > box[0] && out[0] < box[4] && out[2] > box[1] && out[2] < box[5];
}

/* Picks the three lights nearest to a thing, when any are lit. */
s32 EnvLightSelectForZoneGa(StageZone *thing) {
    s32 best[3];
    f32 distance[3];
    s32 i;
    s32 j;
    s32 j_b;
    PointLight *point;

    if (btlLightSlotCount > 0) {
        s32 *b = best;
        f32 *d = distance;
        for (j_b = 0; j_b < 3; j_b++) {
            *b++ = NO_LIGHT;
            *d++ = 99999.9f;
        }
        for (i = 0, point = btlLightSlots; i < POINT_LIGHTS; i++, point++) {
            if ((point->flags & (LIGHT_USED | LIGHT_STAGE)) == (LIGHT_USED | LIGHT_STAGE) && point->level > 0.0f && point->color.intensity > 0.0f) {
                if (UtilPointInTurnedRect(&thing->area, &point->position, point->farRange)) {
                    for (j = 0; j < 3; j++) {
                        if (point->position.y < distance[j]) {
                            if (j < 2) {
                                best[2] = best[1];
                                distance[2] = distance[1];
                            }
                            if (j == 0) {
                                best[1] = best[0];
                                distance[1] = distance[0];
                            }
                            best[j] = i;
                            distance[j] = point->position.y;
                            break;
                        }
                    }
                }
            }
        }
        btlLightPicked.index[0] = best[0];
        btlLightPicked.index[1] = best[1];
        btlLightPicked.index[2] = best[2];
    } else if (btlLightFade.value >= 1.0f) {
        return 0;
    }
    if (btlLightPicked.index[0] == NO_LIGHT && btlLightFade.value >= 1.0f) {
        return 0;
    }
    EnvLightApplyPickedGa();
    return 1;
}

/* Dims the field to target over some frames; with flag 1 all but the unit, the
   ones it aims at and their partners. */
void BtlLightFadeStart(Actor *unit, s32 flags, s32 frames, f32 target) {
    Actor *p;
    Actor *other;
    s32 i;
    u32 bit;
    s32 aimed;

    btlLightFade.floor = target;
    btlLightFade.flags = flags;
    if (flags & 0x10) {
        EnvStageSetFlags(0x11);
        EnvSkySetBrightness(1.0f);
        btlFogPending = 1;
    } else {
        EnvStageSetFlags(1);
    }
    if (frames <= 0) {
        frames = 1;
    }
    if (flags & 1) {
        for (i = 0, p = btlUnits; i < 12; i++, p++) {
            p->visible &= ~ UNIT_STAYS_LIT;
        }
        if (unit != NULL) {
            unit->visible |= UNIT_STAYS_LIT;
            if (unit->owner != 0) {
                btlUnits[unit->owner].visible |= UNIT_STAYS_LIT;
            }
            aimed = BtlAreaTargetMask(unit);
            for (bit = 0x800, other = &btlUnits[11]; bit != 0; bit >>= 1, other--) {
                if (aimed & bit) {
                    other->visible |= UNIT_STAYS_LIT;
                    if (other->owner != 0) {
                        btlUnits[other->owner].visible |= UNIT_STAYS_LIT;
                    }
                }
            }
        }
        btlLightFade.step = (btlLightFade.floor - btlLightFade.value) / (f32)frames;
    } else {
        btlLightFade.step = (1.0f - btlLightFade.value) / (f32)frames;
    }
}

/* Steps a fade between a floor and full. */
void EnvLightFadeUpdate(void) {
    if (btlLightFade.step != 0.0f) {
        btlLightFade.value += btlLightFade.step;
        if (btlLightFade.value >= 1.0f) {
            btlLightFade.value = 1.0f;
            btlLightFade.step = 0.0f;
        } else if (btlLightFade.value <= btlLightFade.floor) {
            btlLightFade.value = btlLightFade.floor;
            btlLightFade.step = 0.0f;
        }
        btlLight.dim = btlLightFade.value * 0.6f + 0.4f;
        if (!(btlLightFade.flags & 0x10)) {
            EnvSkySetBrightness(btlLightFade.value * 0.65f + 0.35f);
            btlFogBrightness = btlLightFade.value;
            btlFogPending = 2;
        }
    }
}

void EnvLightUpdate(void) {
    EnvLightFadeUpdate();
    DrawViewSet(0);
}

/* The debug menu's pages for the sixteen point lights and the ambient light,
   which also draws a marker over each light. */
void DbgBtlEnvLightPage(void) {
    BtlSprite sprite;
    f32 colour[4];
    PointLight *light;
    PointLight *each;
    f32 step;
    f32 dx;
    f32 dz;
    s32 i;

    if (btlDebugUnit < 0x10) {
        light = &btlLightSlots[btlDebugUnit];
        if (btlPads[1].held & PAD_Y) {
            dx = njSin((s32)(((f32 (*)(f32, f32)) *(s32 *)atan2fSlot)(btlPads[1].stickY, btlPads[1].stickX) * 65536.0 / 6.283184) - btlCameraShot.yaw);
            dz = njCos((s32)(((f32 (*)(f32, f32)) *(s32 *)atan2fSlot)(btlPads[1].stickY, btlPads[1].stickX) * 65536.0 / 6.283184) - btlCameraShot.yaw);
            light->position.x -= njSqrt(btlPads[1].stickY * btlPads[1].stickY + btlPads[1].stickX * btlPads[1].stickX) * dz * 0.0625f;
            light->position.z -= njSqrt(btlPads[1].stickY * btlPads[1].stickY + btlPads[1].stickX * btlPads[1].stickX) * dx * 0.0625f;
        }
        if (btlPads[1].pressed & PAD_UP) {
            if (--btlDebugCursor < 0) {
                btlDebugCursor = 14;
            }
        } else if (btlPads[1].pressed & PAD_DOWN) {
            if (++btlDebugCursor >= 15) {
                btlDebugCursor = 0;
            }
        } else if (btlPads[1].pressed & (PAD_LEFT | PAD_RIGHT)) {
            step = 1.0f;
            if (btlPads[1].held & PAD_A) {
                step = 10.0f;
            }
            if (btlPads[1].pressed & PAD_LEFT) {
                step = -step;
            }
            switch (btlDebugCursor) {
            case 0:
                if (step < 0.0f) {
                    if (--btlDebugUnit < 0) {
                        btlDebugUnit = 0x10;
                    }
                } else {
                    if (++btlDebugUnit >= 0x11) {
                        btlDebugUnit = 0;
                    }
                }
                light = &btlLightSlots[btlDebugUnit];
                break;
            case 1:
                light->flags ^= LIGHT_USED;
                if (light->flags & LIGHT_USED) {
                    btlLightSlotCount++;
                } else {
                    btlLightSlotCount--;
                }
                break;
            case 2:
                light->flags ^= LIGHT_STAGE;
                break;
            case 3:
                light->flags ^= 0x40000;
                break;
            case 4:
                light->level += step * 0.01;
                if (light->level < 0.0f) {
                    light->level = 0.0f;
                } else if (light->level > 1.0f) {
                    light->level = 1.0f;
                }
                break;
            case 5:
                light->color.intensity += step * 0.01;
                break;
            case 6:
                light->color.r += step * 0.01;
                break;
            case 7:
                light->color.g += step * 0.01;
                break;
            case 8:
                light->color.b += step * 0.01;
                break;
            case 9:
                light->position.x += step * 10.0f;
                break;
            case 10:
                light->position.y += step * 10.0f;
                break;
            case 11:
                light->position.z += step * 10.0f;
                break;
            case 12:
                light->nearRange += step * 10.0f;
                break;
            case 13:
                light->farRange += step * 10.0f;
                break;
            case 14:
                if (0.0f < step) {
                    if (--btlDebugColumn < 0) {
                        btlDebugColumn = 11;
                    }
                } else {
                    if (++btlDebugColumn >= 12) {
                        btlDebugColumn = 0;
                    }
                }
                break;
            }
        }
        if ((btlPads[1].pressed & PAD_A) && btlDebugCursor == 14 && btlDebugUnit < 0x10) {
            light->flags ^= 1 << btlDebugColumn;
        }
        if (btlDebugCursor < 9) {
            DbgBtlPrintCursor(1, btlDebugCursor + 9);
        } else {
            DbgBtlPrintCursor(0x14, btlDebugCursor + 1);
        }
        PRINT(0x30009, dbgEnvLightPageDebugUnitText, btlDebugUnit);
        PRINT(0x3000A, dbgEnvLightPageLine1Text);
        DbgBtlPrintOnOff(9, 0xA, light->flags & LIGHT_USED);
        PRINT(0x3000B, dbgEnvLightPageLine2Text);
        DbgBtlPrintOnOff(0xA, 0xB, light->flags & LIGHT_STAGE);
        PRINT(0x3000C, dbgEnvLightPageLine3Text);
        DbgBtlPrintOnOff(0xA, 0xC, light->flags & 0x40000);
        PRINT(0x3000D, dbgEnvLightPageLevelText, light->level);
        PRINT(0x3000E, dbgEnvLightPageColorIntensityText, light->color.intensity);
        PRINT(0x3000F, dbgEnvLightPageColorRText, light->color.r);
        PRINT(0x30010, dbgEnvLightPageColorGText, light->color.g);
        PRINT(0x30011, dbgEnvLightPageColorBText, light->color.b);
        PRINT(0x16000A, dbgEnvLightPagePositionXText, light->position.x);
        PRINT(0x16000B, dbgEnvLightPagePositionYText, light->position.y);
        PRINT(0x16000C, dbgEnvLightPagePositionZText, light->position.z);
        PRINT(0x16000D, dbgEnvLightPageNearRangeText, light->nearRange);
        PRINT(0x16000E, dbgEnvLightPageFarRangeText, light->farRange);
        PRINT(0x16000F, dbgEnvLightPageLine4Text);
        ((s32 (*)(s32, s32, s32)) *(s32 *)njPrintBSlot)(0x1A000F, (u16)light->flags, 0xC);
        if (btlDebugCursor == 14) {
            PRINT(((0x25 - btlDebugColumn) << 16) | 0x10, dbgEnvLightPageCursorMarkText);
        }
    } else {
        if (btlPads[1].pressed & PAD_UP) {
            if (--btlDebugCursor < 0) {
                btlDebugCursor = 18;
            }
        } else if (btlPads[1].pressed & PAD_DOWN) {
            if (++btlDebugCursor >= 19) {
                btlDebugCursor = 0;
            }
        } else if (btlPads[1].pressed & (PAD_LEFT | PAD_RIGHT)) {
            step = 1.0f;
            if (btlPads[1].held & PAD_A) {
                step = 10.0f;
            }
            if (btlPads[1].pressed & PAD_LEFT) {
                step = -step;
            }
            switch (btlDebugCursor) {
            case 0:
                if (step < 0.0f) {
                    if (--btlDebugUnit < 0) {
                        btlDebugUnit = 0x10;
                    }
                } else {
                    if (++btlDebugUnit >= 0x11) {
                        btlDebugUnit = 0;
                    }
                }
                break;
            case 1:
                btlLight.groundLevel += step * 0.01;
                if (btlLight.groundLevel < 0.0f) {
                    btlLight.groundLevel = 0.0f;
                } else if (btlLight.groundLevel > 1.0f) {
                    btlLight.groundLevel = 1.0f;
                }
                break;
            case 2:
                btlLight.ground.intensity += step * 0.01;
                break;
            case 3:
                btlLight.ground.r += step * 0.01;
                break;
            case 4:
                btlLight.ground.g += step * 0.01;
                break;
            case 5:
                btlLight.ground.b += step * 0.01;
                break;
            case 6:
                btlLight.dim += step * 0.01;
                break;
            case 7:
                btlLight.level += step * 0.01;
                if (btlLight.level < 0.0f) {
                    btlLight.level = 0.0f;
                } else if (btlLight.level > 1.0f) {
                    btlLight.level = 1.0f;
                }
                break;
            case 8:
                btlLight.sun.intensity += step * 0.01;
                break;
            case 9:
                btlLight.sun.r += step * 0.01;
                break;
            case 10:
                btlLight.sun.g += step * 0.01;
                break;
            case 11:
                btlLight.sun.b += step * 0.01;
                break;
            case 12:
                btlLight.ambient += step * 0.01;
                break;
            case 13:
                btlLight.sunPosition.x += step * 10.0f;
                break;
            case 14:
                btlLight.sunPosition.y += step * 10.0f;
                break;
            case 15:
                btlLight.sunPosition.z += step * 10.0f;
                break;
            case 16:
                envShadowLightDir.x += step * 0.01f;
                break;
            case 17:
                envShadowLightDir.y += step * 0.01f;
                break;
            case 18:
                envShadowLightDir.z += step * 0.01f;
                break;
            }
            btlLight.direction = envShadowLightDir;
            (*(void (**)(NJS_VECTOR *))njUnitVectorSlot)(&btlLight.direction);
            envShadowMatrix[4] = -btlLight.direction.x / btlLight.direction.y;
            envShadowMatrix[6] = -btlLight.direction.z / btlLight.direction.y;
        }
        if (btlDebugCursor < 7) {
            DbgBtlPrintCursor(1, btlDebugCursor + 9);
        } else {
            DbgBtlPrintCursor(0x14, btlDebugCursor + 3);
        }
        PRINT(0x30009, dbgEnvLightPageLine5Text);
        PRINT(0x3000A, dbgEnvLightPageLevelText, btlLight.groundLevel);
        PRINT(0x3000B, dbgEnvLightPageColorIntensityText, btlLight.ground.intensity);
        PRINT(0x3000C, dbgEnvLightPageColorRText, btlLight.ground.r);
        PRINT(0x3000D, dbgEnvLightPageColorGText, btlLight.ground.g);
        PRINT(0x3000E, dbgEnvLightPageColorBText, btlLight.ground.b);
        PRINT(0x3000F, dbgEnvLightPageDimText, btlLight.dim);
        PRINT(0x160009, dbgEnvLightPageLine6Text);
        PRINT(0x16000A, dbgEnvLightPageLevelText, btlLight.level);
        PRINT(0x16000B, dbgEnvLightPageColorIntensityText, btlLight.sun.intensity);
        PRINT(0x16000C, dbgEnvLightPageColorRText, btlLight.sun.r);
        PRINT(0x16000D, dbgEnvLightPageColorGText, btlLight.sun.g);
        PRINT(0x16000E, dbgEnvLightPageColorBText, btlLight.sun.b);
        PRINT(0x16000F, dbgEnvLightPageDimText, btlLight.ambient);
        PRINT(0x160010, dbgEnvLightPagePositionXText, btlLight.sunPosition.x);
        PRINT(0x160011, dbgEnvLightPagePositionYText, btlLight.sunPosition.y);
        PRINT(0x160012, dbgEnvLightPagePositionZText, btlLight.sunPosition.z);
        PRINT(0x160013, dbgEnvLightPageXText, envShadowLightDir.x);
        PRINT(0x160014, dbgEnvLightPageYText, envShadowLightDir.y);
        PRINT(0x160015, dbgEnvLightPageZText, envShadowLightDir.z);
    }
    PRINT(0x10007, dbgEnvLightPageTitleText);
    sprite.sx = 1.0f;
    sprite.ang = 0;
    sprite.tlist = btlFxTexList;
    sprite.tanim = dbgLightMarkAnim;
    sprite.sy = 1.0f;
    each = btlLightSlots;
    ((void (*)(s32, s32)) *(s32 *)njColorBlendingModeSlot)(0, 8);
    RENDER_STATE(1, 0xA);
    for (i = 0; i < POINT_LIGHTS; i++, each++) {
        if ((each->flags & LIGHT_USED) && each->level > 0.0f) {
            *(Colour00123770 *)colour = *(Colour00123770 *)&each->color.intensity;
            colour[0] *= each->level;
            njSetConstantMaterial(colour);
            sprite.p = each->position;
            njDrawSprite3D(&sprite, 0, 0x32);
        }
    }
    colour[3] = 1.0f;
    colour[2] = 1.0f;
    colour[1] = 1.0f;
    colour[0] = 1.0f;
    njSetConstantMaterial(colour);
    ((void (*)(s32, s32)) *(s32 *)njColorBlendingModeSlot)(0, 8);
    ((void (*)(s32, s32)) *(s32 *)njColorBlendingModeSlot)(1, 6);
}
