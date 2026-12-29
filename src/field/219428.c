#include "common.h"

typedef struct Light {
    s16 active;
    s16 index;
    f32 pos[3];
    f32 offset[3];
    s32 unk1C;
    f32 distance;
    f32 reach;
    u8 pad28[0xC];
    struct Light *prev;
    struct Light *next;
} Light;
typedef struct {
    u8 pad0[0x1C];
    f32 radius;
    f32 size;
    u8 pad24[0x24];
} LightBody;
typedef struct {
    s32 unk0;
    Light nodes[1];
} Lights;
typedef struct {
    s32 count;
    s32 unk4;
    LightBody bodies[1];
} LightBodies;
extern Lights *gFldLightViewList;
extern LightBodies *gFldPointLights;
extern Light *gModelLightList;
extern void MtxTransformFull(f32 *, f32 *);
extern f32 InvSqrt(f32);

/* links the lights that reach a point into gModelLightList, nearest first, and counts them */
s32 FldPointLightCollect(f32 *at, f32 extra) {
    f32 center[8];
    Light *node;
    Light *other;
    f32 *p;
    LightBody *body;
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
        node = &gFldLightViewList->nodes[i];
        body = &gFldPointLights->bodies[i];
        if (node->active == 0)
            continue;
        p = center;
        dx = p[0] - node->pos[0];
        dy = p[1] - node->pos[1];
        dz = p[2] - node->pos[2];
        d2 = dx * dx + dy * dy + dz * dz;
        reach = body->size + extra;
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
        radius = body->radius;
        node->index = i;
        node->distance = d2;
        node->reach = radius * radius;
        node->offset[0] = dx * len;
        node->offset[1] = dy * len;
        node->offset[2] = dz * len;
    }
    return found;
}
