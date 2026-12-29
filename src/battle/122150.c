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

extern Lamp00122150 D_00164B98[];
extern Nearest00122150 D_16D730;
extern s32 D_0016D74C;
extern void func_00122550(void);

typedef struct {
    s32 type;               /* +0x0 */
    u8 pad4[4];
    u32 flags;              /* +0x8 */
    u8 padC[4];
    f32 ambient[4];         /* +0x10 */
} Object00122150;

extern f32 D_00164E98[];
extern void DrawViewSetBlend(s32, f32);
extern void func_00121D60(s32, f32);

static inline s32 Skip(Object00122150 *object) {
    s32 bit = 0;

    if (object != NULL) {
        bit = 1 << object->type;
    }
    return bit;
}

/* Picks the lamps nearest `at` for drawing `object`; returns whether to draw lit. */
s32 func_00122150(f32 *at, Object00122150 *object) {
    s32 nearest[3];
    f32 distance[3];
    Lamp00122150 *lamp;
    f32 away;
    s32 i;
    s32 j;
    s32 k;

    if (object != NULL && object->ambient[0] > 0.0f) {
        D_16D730.ambient[0] = object->ambient[0];
        D_16D730.ambient[1] = object->ambient[1];
        D_16D730.ambient[2] = object->ambient[2];
        D_16D730.ambient[3] = object->ambient[3];
    } else if (D_0016D74C == 0) {
        if (object == NULL) {
            return 0;
        }
        if (object->flags & 0x10) {
            DrawViewSetBlend(1, D_00164E98[object->type]);
        } else if (0.0f < D_00164E98[object->type]) {
            DrawViewSetBlend(0, D_00164E98[object->type]);
        }
        return 0;
    } else {
        D_16D730.ambient[0] = D_16D730.ambient[1] = D_16D730.ambient[2] = D_16D730.ambient[3] = 0.0f;
    }
    {
        s32 *n = nearest;
        f32 *d = distance;

        for (j = 0; j < 3; j++) {
            *n++ = 16;
            *d++ = 99999.9f;
        }
    }
    for (i = 0, lamp = D_00164B98; i < 16; i++, lamp++) {
        if ((lamp->flags & 0x10000) && !(lamp->flags & Skip(object))) {
            away = (*(f32 (**)(f32 *, f32 *))njDistanceP2PSlot)(at, lamp->place);
            if (away < lamp->reach[1] && lamp->level > 0.0f && lamp->fade > 0.0f) {
                KEEP(away);
            }
        }
    }
    D_16D730.index[0] = nearest[0];
    D_16D730.index[1] = nearest[1];
    D_16D730.index[2] = nearest[2];
    if (nearest[0] == 16) {
        if (object != NULL) {
            if (object->ambient[0] <= 0.0f) {
                if (object->flags & 0x10) {
                    DrawViewSetBlend(1, D_00164E98[object->type]);
                } else if (0.0f < D_00164E98[object->type]) {
                    DrawViewSetBlend(0, D_00164E98[object->type]);
                }
                return 0;
            }
        } else {
            return 0;
        }
    }
    if (object != NULL) {
        if (object->flags & 0x10) {
            func_00121D60(1, D_00164E98[object->type]);
        } else {
            func_00121D60(0, D_00164E98[object->type]);
        }
    } else {
        func_00121D60(0, 0.0f);
    }
    return 1;
none:
    return 0;
}
