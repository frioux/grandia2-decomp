/* A unit's model points, finding a node of a model tree and collecting its texture numbers. */
#include "battle.h"
#include "common.h"
#include "slots.h"
#include "btl_actor.h"

#undef ModelCalcNodePoints

/* Ninja's node of a model tree. The position is reached through a union. */
typedef struct Object0010D8F0 {
    u32 evalflags;
    void *model;
    union {
        f32 v[3];
        u8 bytes[12];
    } pos;
    s32 ang[3];
    f32 scl[3];
    struct Object0010D8F0 *child;
    struct Object0010D8F0 *sibling;
} Object0010D8F0;

typedef struct {
    u8 pad0[0x20];
    Object0010D8F0 *object;
    u8 pad24[4];
    s32 motion;
    u8 pad2C[0xC];
    f32 frame;
    u8 pad3C[0x44];
    f32 position[3];        /* +0x80 */
    u8 pad8C[0x1C];
    s32 facing;             /* +0xA8 */
    u8 padAC[8];
    f32 scale[3];           /* +0xB4 */
} Unit0010D8F0;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 index;
} Vertex0010D9C0;

typedef struct {
    Vertex0010D9C0 *vertices;
    s32 next;
    s32 count;
    s32 node;
} Walk0010D9C0;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Position0010D9C0;

typedef struct Node0010D9C0 {
    u8 pad0[0x2C];
    struct Node0010D9C0 *child;
    struct Node0010D9C0 *next;
} Node0010D9C0;

typedef struct Node0010DB10 {
    u8 pad0[0x2C];
    struct Node0010DB10 *child;
    struct Node0010DB10 *next;
} Node0010DB10;

typedef struct {
    s32 unk0;
    u16 *code;
} Model0010DB98;

typedef struct Node0010DB98 {
    s32 flags;
    Model0010DB98 *model;
    u8 pad8[0x24];
    struct Node0010DB98 *child;
    struct Node0010DB98 *next;
} Node0010DB98;

void ModelCalcNodePoints(Walk0010D9C0 *walk, Node0010D9C0 *node);

/* Poses a unit's model and moves `count` vertices with the nodes they are on. */
void BtlUnitCalcModelPoints(Unit0010D8F0 *unit, void *vertices, s32 count) {
    Walk0010D9C0 walk;
    Object0010D8F0 *object = unit->object;

    object->pos.v[0] = unit->position[0];
    object->pos.v[1] = unit->position[1];
    object->pos.v[2] = unit->position[2];
    object->scl[0] = unit->scale[0];
    object->ang[1] = *(u16 *)&unit->facing;
    object->scl[1] = unit->scale[1];
    object->scl[2] = unit->scale[2];
    ((s32 (*)(void))*(s32 *)njPushMatrixExSlot)();
    njUnitMatrix(0);
    (*(void (**)(f32, s32))njSetCnkMotionSlot)(unit->frame, unit->motion);
    walk.vertices = vertices;
    walk.count = count;
    walk.next = walk.node = 0;
    ModelCalcNodePoints(&walk, unit->object);
    njPopMatrixEx();
    NO_TAIL_CALL();
}

void ModelCalcNodePoints(Walk0010D9C0 *walk, Node0010D9C0 *node) {
    Vertex0010D9C0 *v;
    Position0010D9C0 pos;

    (*(void (**)(void))njPushMatrixExSlot)();
    (*(void (**)(s32, Node0010D9C0 *, s32))njCnkMotionTransformXYZSlot)(0, node, 0);
    v = &walk->vertices[walk->next];
    while (walk->node == v->index && walk->next < walk->count) {
        pos = *(Position0010D9C0 *)v;
        (*(void (**)(s32, Position0010D9C0 *, Vertex0010D9C0 *))njCalcPointSlot)(0, &pos, v);
        v++;
        walk->next++;
    }
    walk->node++;
    if (walk->next < walk->count && node->child != 0) {
        ModelCalcNodePoints(walk, node->child);
    }
    njPopMatrixEx();
    if (walk->next < walk->count && node->next != 0) {
        ModelCalcNodePoints(walk, node->next);
    }
}

Node0010DB10 *ModelNodeGet(Node0010DB10 *node, s32 *count) {
    Node0010DB10 *found;

    if (--*count < 0) {
        return node;
    }
    if (node->child != 0) {
        found = ModelNodeGet(node->child, count);
    }
    if (*count >= 0 && node->next != 0) {
        found = ModelNodeGet(node->next, count);
    }
    return found;
}

void ModelTexIdAdd(Node0010DB98 *node, s32 delta) {
    u16 *p;
    s32 op;
    u16 word;

  next:
    if (!(node->flags & 8)) {
        p = node->model->code;
        if (p != 0) {
            do {
                word = *p;
                op = word & 0xFF;
                if (op < 8) {
                    p += 1;
                } else if (op < 16) {
                    if (op == 8) {
                        p[1] += delta;
                    }
                    p += 2;
                } else if (op == 0xFF) {
                    break;
                } else {
                    if (op >= 0x40) {
                        *p = word | 0x8000;
                    }
                    p += 1;
                    p += *(s16 *)p + 1;
                }
            } while (p != 0);
        }
    }
    if (node->child != 0) {
        ModelTexIdAdd(node->child, delta);
    }
    if (node->next != 0) {
        node = node->next;
        goto next;
    }
}
