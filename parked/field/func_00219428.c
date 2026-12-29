/* score 2505 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct S219428Node {
    s16 active;
    s16 index;
    f32 pos[3];
    f32 offset[3];
    s32 unk1C;
    f32 distance;
    f32 reach;
    u8 pad28[0xC];
    struct S219428Node *prev;
    struct S219428Node *next;
} S219428Node;
typedef struct  {
    u8 pad0[0x1C];
    f32 radius;
    f32 size;
    u8 pad24[0x24];
} S219428Body;
typedef struct  {
    s32 unk0;
    S219428Node nodes[1];
} S219428Nodes;
typedef struct  {
    s32 count;
    s32 unk4;
    S219428Body bodies[1];
} S219428Bodies;
extern S219428Nodes *gFldLightViewList;
extern S219428Bodies *gFldPointLights;
extern S219428Node *gModelLightList;
extern void MtxTransformFull(f32 *, f32 *);
extern f32 InvSqrt(f32);

s32 FldPointLightCollect(f32 *at, f32 extra) {
    f32 center[0x8];
    S219428Node *node;
    S219428Node *other;
    S219428Body *body;
    s32 count;
    s32 found;
    s32 i;
    s16 temp_new;
    center[0] = *(at++);
    gModelLightList = 0;
    found = 0;
    temp_new = gFldPointLights->count;
    count = temp_new;
    center[1] = at[0];
    center[3] = 1.0f;
    center[2] = at[1];
    MtxTransformFull(center, center);
    for (i = 3; i < count; i++) {
        node = &gFldLightViewList->nodes[i];
        body = &gFldPointLights->bodies[i];
        do {
            if (node->active != 0) {
                f32 dx = center[0] - node->pos[0];
                f32 dy = center[1] - node->pos[1];
                f32 dz = center[2] - node->pos[2];
                f32 reach = body->size + extra;
                f32 d2 = (dz * dz) + ((dx * dx) + (dy * dy));
                f32 len = InvSqrt(d2);
                f32 x;
                f32 y;
                f32 z;
                f32 radius;
                if ((reach * reach) < d2) {
                    continue;
                }
                x = dx * len;
                do {
                }
                while (0);
                y = dy * len;
                z = dz * len;
                radius = body->radius;
                do {
                    found++;
                }
                while (0);
                if (gModelLightList == 0) {
                    do {
                        gModelLightList = node;
                    }
                    while (0);
                    node->prev = 0;
                    node->next = 0;
                } else {
                    for (other = gModelLightList;;) {
                        if (d2 < other->distance) {
                            if (other->prev != 0) {
                                other->prev->next = node;
                                node->prev = other->prev;
                                other->prev = node;
                                node->next = other;
                            } else {
                                node->next = other;
                                node->prev = 0;
                                gModelLightList = node;
                                do {
                                }
                                while (0);
                                other->prev = node;
                            }
                            break;
                        }
                        if (other->next == 0) {
                            other->next = node;
                            node->prev = other;
                            node->next = 0;
                            break;
                        }
                        other = other->next;
                    }
                }
                node->offset[2] = z;
                node->index = i;
                node->distance = d2;
                do {
                }
                while (0);
                node->reach = radius * radius;
                node->offset[0] = x;
                node->offset[1] = y;
            }
        }
        while (0);
    }
    return found;
}
