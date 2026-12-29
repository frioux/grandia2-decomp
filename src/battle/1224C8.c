#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

typedef struct {
    f32 x, y, z;
} Vec3;


typedef struct {
    u32 flags;
    f32 level;              /* +0x4 */
    f32 place[3];           /* +0x8 */
    f32 fade;               /* +0x14 */
    f32 colour[3];          /* +0x18 */
    f32 aim[2];             /* +0x24 */
} Lamp00122550;

typedef struct {
    u8 pad0[0xC];
    f32 fade;               /* +0xC */
    u8 pad10[0x10];
    f32 unk20;              /* +0x20 */
    f32 ambient[3];         /* +0x24 */
    u8 pad30[0xC];
    Vec3 unk3C;
    Lamp00122550 lamp[16];  /* +0x48 */
} Light00122550;

extern Light00122550 btlLight;

void EnvLightSetWhite(void) {
    Light00122550 *c = &btlLight;
    Vec3 v;

    njCnkSetEasyLightColor(1.0f, 1.0f, 1.0f);
    njCnkSetEasyLightIntensity(0.0f, c->fade);
    (*(s32 (**)(s32, Vec3 *, Vec3 *))njCalcVectorSlot)(0, &c->unk3C, &v);
    njCnkSetEasyLight(v.x, v.y, v.z);
}

typedef struct {
    s32 index[3];
} Nearest00122550;

extern Nearest00122550 btlLightPicked;

/* Hands the ambient light and up to three lamps to the renderer. */
void EnvLightApplyPicked(void) {
    Light00122550 *light;
    Lamp00122550 *lamps;
    Lamp00122550 *lamp;
    s32 slot;
    s32 i;
    s32 n;
    f32 r;
    f32 g;
    f32 b;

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
    lamps = light->lamp;
    njCnkSetEasyMultiLightSwitch(1, 0);
    r = light->ambient[0];
    g = light->ambient[1];
    b = light->ambient[2];
    njCnkSetEasyMultiAmbient(r * light->fade, g * light->fade, b * light->fade);
    for (i = 0; i < 3; i++) {
        if (i == 0) {
            if (btlLightPicked.index[0] == 16) {
                break;
            }
            slot = 2;
            lamp = &lamps[btlLightPicked.index[0]];
        } else if (i == 1) {
            if (btlLightPicked.index[1] == 16) {
                break;
            }
            slot = 3;
            lamp = &lamps[btlLightPicked.index[1]];
        } else {
            if (btlLightPicked.index[2] == 16) {
                break;
            }
            slot = 4;
            lamp = &lamps[btlLightPicked.index[2]];
        }
        njCnkSetEasyMultiLightColor(slot, lamp->colour[0] * lamp->fade * lamp->level,
                                                   lamp->colour[1] * lamp->fade * lamp->level,
                                                   lamp->colour[2] * lamp->fade * lamp->level);
        njCnkSetEasyMultiLightPoint(slot, lamp->place[0], lamp->place[1], lamp->place[2]);
        njCnkSetEasyMultiLightRange(slot, lamp->aim[0], lamp->aim[1]);
        njCnkSetEasyMultiLightSwitch(slot, 1);
    }
    njCnkSetEasyMultiLightMatrices();
}

/* The same as EnvLightApplyPicked for the other renderer, at half the lamps. */
void EnvLightApplyPickedGa(void) {
    Light00122550 *light;
    Lamp00122550 *lamps;
    Lamp00122550 *lamp;
    s32 slot;
    s32 i;
    s32 n;
    f32 r;
    f32 g;
    f32 b;

    func_0025DC70();
    if (btlLightPicked.index[2] != 16) {
        njCnkSetGaMultiLightNum(4);
    } else if (btlLightPicked.index[1] != btlLightPicked.index[2]) {
        njCnkSetGaMultiLightNum(3);
    } else if (btlLightPicked.index[0] != btlLightPicked.index[1]) {
        njCnkSetGaMultiLightNum(2);
    } else {
        njCnkSetGaMultiLightNum(1);
    }
    light = &btlLight;
    lamps = light->lamp;
    njCnkSetGaMultiLightSwitch(1, 0);
    r = light->ambient[0];
    g = light->ambient[1];
    b = light->ambient[2];
    njCnkSetGaMultiAmbient(r * light->unk20 * light->fade, g * light->unk20 * light->fade, b * light->unk20 * light->fade);
    for (i = 0; i < 3; i++) {
        if (i == 0) {
            if (btlLightPicked.index[0] == 16) {
                break;
            }
            slot = 2;
            lamp = &lamps[btlLightPicked.index[0]];
        } else if (i == 1) {
            if (btlLightPicked.index[1] == 16) {
                break;
            }
            slot = 3;
            lamp = &lamps[btlLightPicked.index[1]];
        } else {
            if (btlLightPicked.index[2] == 16) {
                break;
            }
            slot = 4;
            lamp = &lamps[btlLightPicked.index[2]];
        }
        njCnkSetGaMultiLightColor(slot, lamp->colour[0] * lamp->fade * lamp->level * 0.5f,
                                                   lamp->colour[1] * lamp->fade * lamp->level * 0.5f,
                                                   lamp->colour[2] * lamp->fade * lamp->level * 0.5f);
        njCnkSetGaMultiLightPoint(slot, lamp->place[0], lamp->place[1], lamp->place[2]);
        njCnkSetGaMultiLightRange(slot, lamp->aim[0], lamp->aim[1]);
        njCnkSetGaMultiLightSpecular(slot, 0);
        njCnkSetGaMultiLightSwitch(slot, 1);
    }
    njCnkSetGaMultiExtraColorSwitch(0);
    func_0025E0B8(0);
    njCnkSetGaMultiLightMatrices();
}

typedef struct {
    u32 flags;
    f32 level;              /* +0x4 */
    f32 place[3];           /* +0x8 */
    f32 fade;               /* +0x14 */
    f32 colour[3];          /* +0x18 */
    f32 reach[2];           /* +0x24 */
} Lamp00122150;

typedef struct {
    s32 index[3];
    f32 ambient[4];         /* +0xC */
} Nearest00122150;

/* Keeps the three lamps with the smallest distances. */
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

extern Lamp00122150 btlLightSlots[];
extern s32 btlLightSlotCount;
extern void EnvLightApplyPicked(void);

typedef struct {
    f32 x0, z0, x1, z1;
} Box00122A10;


/* Picks the lamps that reach into a box on the ground. */
s32 EnvLightPickForBox(Box00122A10 *box) {
    s32 nearest[3];
    f32 distance[3];
    Lamp00122150 *lamp;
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
            *n++ = 16;
            *d++ = 99999.9f;
        }
    }
    for (i = 0, lamp = btlLightSlots; i < 16; i++, lamp++) {
        if ((lamp->flags & 0x30000) == 0x30000 && lamp->level > 0.0f && lamp->fade > 0.0f) {
            hit = 0;
            reach = njSqrt(lamp->reach[1] * lamp->reach[1] - lamp->place[1] * lamp->place[1]);
            if (box->x0 <= lamp->place[0] && lamp->place[0] <= box->x1) {
                if (box->z0 - reach <= lamp->place[2] && lamp->place[2] <= box->z1 + reach) {
                    hit = 1;
                }
            } else if (lamp->place[2] >= box->z0 && lamp->place[2] <= box->z1) {
                if (box->x0 - reach <= lamp->place[0] && lamp->place[0] <= box->x1 + reach) {
                    hit = 1;
                }
            } else if (njSqrt((lamp->place[0] - box->x0) * (lamp->place[0] - box->x0) +
                            (lamp->place[2] - box->z0) * (lamp->place[2] - box->z0)) < reach ||
                       njSqrt((lamp->place[0] - box->x0) * (lamp->place[0] - box->x0) +
                            (lamp->place[2] - box->z1) * (lamp->place[2] - box->z1)) < reach ||
                       njSqrt((lamp->place[0] - box->x1) * (lamp->place[0] - box->x1) +
                            (lamp->place[2] - box->z1) * (lamp->place[2] - box->z1)) < reach ||
                       njSqrt((lamp->place[0] - box->x1) * (lamp->place[0] - box->x1) +
                            (lamp->place[2] - box->z0) * (lamp->place[2] - box->z0)) < reach) {
                hit = 1;
            }
            if (hit == 1) {
                KEEP(lamp->place[1]);
            }
        }
    }
    btlLightPicked.index[0] = nearest[0];
    btlLightPicked.index[1] = nearest[1];
    btlLightPicked.index[2] = nearest[2];
    if (nearest[0] == 16) {
        return 0;
    }
    EnvLightApplyPicked();
    return 1;
}

extern void EnvLightApplyPickedGa(void);
extern f32 envDimCur;

/* The same, keeping the lamps already picked unless they have faded out. */
s32 EnvLightPickForBoxGa(Box00122A10 *box) {
    s32 nearest[3];
    f32 distance[3];
    Lamp00122150 *lamp;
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
                *n++ = 16;
                *d++ = 99999.9f;
            }
        }
        for (i = 0, lamp = btlLightSlots; i < 16; i++, lamp++) {
            if ((lamp->flags & 0x30000) == 0x30000 && lamp->level > 0.0f && lamp->fade > 0.0f) {
                hit = 0;
                reach = njSqrt(lamp->reach[1] * lamp->reach[1] - lamp->place[1] * lamp->place[1]);
                if (box->x0 <= lamp->place[0] && lamp->place[0] <= box->x1) {
                    if (box->z0 - reach <= lamp->place[2] && lamp->place[2] <= box->z1 + reach) {
                        hit = 1;
                    }
                } else if (lamp->place[2] >= box->z0 && lamp->place[2] <= box->z1) {
                    if (box->x0 - reach <= lamp->place[0] && lamp->place[0] <= box->x1 + reach) {
                        hit = 1;
                    }
                } else if (njSqrt((lamp->place[0] - box->x0) * (lamp->place[0] - box->x0) +
                                (lamp->place[2] - box->z0) * (lamp->place[2] - box->z0)) < reach ||
                           njSqrt((lamp->place[0] - box->x0) * (lamp->place[0] - box->x0) +
                                (lamp->place[2] - box->z1) * (lamp->place[2] - box->z1)) < reach ||
                           njSqrt((lamp->place[0] - box->x1) * (lamp->place[0] - box->x1) +
                                (lamp->place[2] - box->z1) * (lamp->place[2] - box->z1)) < reach ||
                           njSqrt((lamp->place[0] - box->x1) * (lamp->place[0] - box->x1) +
                                (lamp->place[2] - box->z0) * (lamp->place[2] - box->z0)) < reach) {
                    hit = 1;
                }
                if (hit == 1) {
                    KEEP(lamp->place[1]);
                }
            }
        }
        btlLightPicked.index[0] = nearest[0];
        btlLightPicked.index[1] = nearest[1];
        btlLightPicked.index[2] = nearest[2];
    } else if (1.0f <= envDimCur) {
        return 0;
    }
    if (btlLightPicked.index[0] == 16 && 1.0f <= envDimCur) {
        return 0;
    }
    EnvLightApplyPickedGa();
    return 1;
}

typedef struct {
    u8 pad0[4];
    s32 angle;
    f32 left, top, right, bottom;
    f32 x, z;
} Area123150;

/* Tests whether a point of the ground is inside a turned rectangle that is
 * widened by `margin`. */
s32 UtilPointInTurnedRect(Area123150 *area, Vec3f *point, f32 margin) {
    f32 local[4];
    f32 out[4];
    f32 box[8];

    box[0] = area->left - margin;
    box[1] = area->top - margin;
    box[4] = area->right + margin;
    box[5] = area->bottom + margin;
    ((s32 (*)(void)) *(s32 *)njPushMatrixExSlot)();
    ((void (*)(s32)) *(s32 *)njUnitMatrixSlot)(0);
    ((void (*)(s32, s32)) *(s32 *)njRotateYSlot)(0, -area->angle);
    local[0] = point->x - area->x;
    local[2] = point->z - area->z;
    ((void (*)(s32, f32 *, f32 *)) *(s32 *)njCalcPointSlot)(0, local, out);
    ((s32 (*)(void)) *(s32 *)njPopMatrixExSlot)();
    return out[0] > box[0] && out[0] < box[4] && out[2] > box[1] && out[2] < box[5];
}
