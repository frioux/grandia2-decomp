#include "common.h"
#include "slots.h"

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
