#include "common.h"
#include "slots.h"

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
extern Nearest00122150 btlLightPicked;
extern s32 btlLightSlotCount;
extern void EnvLightApplyPicked(void);

typedef struct {
    s32 type;               /* +0x0 */
    u8 pad4[4];
    u32 flags;              /* +0x8 */
    u8 padC[4];
    f32 ambient[4];         /* +0x10 */
} Object00122150;

extern f32 btlUnitBlend[];
extern void DrawViewSetBlend(s32, f32);
extern void EnvLightApplyForObject(s32, f32);

static inline s32 Skip(Object00122150 *object) {
    s32 bit = 0;

    if (object != NULL) {
        bit = 1 << object->type;
    }
    return bit;
}

/* Picks the lamps nearest `at` for drawing `object`; returns whether to draw lit. */
s32 EnvLightPickNearest(f32 *at, Object00122150 *object) {
    s32 nearest[3];
    f32 distance[3];
    Lamp00122150 *lamp;
    f32 away;
    s32 i;
    s32 j;
    s32 k;

    if (object != NULL && object->ambient[0] > 0.0f) {
        btlLightPicked.ambient[0] = object->ambient[0];
        btlLightPicked.ambient[1] = object->ambient[1];
        btlLightPicked.ambient[2] = object->ambient[2];
        btlLightPicked.ambient[3] = object->ambient[3];
    } else if (btlLightSlotCount == 0) {
        if (object == NULL) {
            return 0;
        }
        if (object->flags & 0x10) {
            DrawViewSetBlend(1, btlUnitBlend[object->type]);
        } else if (0.0f < btlUnitBlend[object->type]) {
            DrawViewSetBlend(0, btlUnitBlend[object->type]);
        }
        return 0;
    } else {
        btlLightPicked.ambient[0] = btlLightPicked.ambient[1] = btlLightPicked.ambient[2] = btlLightPicked.ambient[3] = 0.0f;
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
        if ((lamp->flags & 0x10000) && !(lamp->flags & Skip(object))) {
            away = (*(f32 (**)(f32 *, f32 *))njDistanceP2PSlot)(at, lamp->place);
            if (away < lamp->reach[1] && lamp->level > 0.0f && lamp->fade > 0.0f) {
                KEEP(away);
            }
        }
    }
    btlLightPicked.index[0] = nearest[0];
    btlLightPicked.index[1] = nearest[1];
    btlLightPicked.index[2] = nearest[2];
    if (nearest[0] == 16) {
        if (object != NULL) {
            if (object->ambient[0] <= 0.0f) {
                if (object->flags & 0x10) {
                    DrawViewSetBlend(1, btlUnitBlend[object->type]);
                } else if (0.0f < btlUnitBlend[object->type]) {
                    DrawViewSetBlend(0, btlUnitBlend[object->type]);
                }
                return 0;
            }
        } else {
            return 0;
        }
    }
    if (object != NULL) {
        if (object->flags & 0x10) {
            EnvLightApplyForObject(1, btlUnitBlend[object->type]);
        } else {
            EnvLightApplyForObject(0, btlUnitBlend[object->type]);
        }
    } else {
        EnvLightApplyForObject(0, 0.0f);
    }
    return 1;
none:
    return 0;
}
