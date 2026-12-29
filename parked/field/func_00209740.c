/* score 60 - one compare is scheduled an instruction later */
#include "common.h"

typedef struct NJS_OBJ {
    s32 flags;
    void *model;
    f32 pos[3];
    s32 ang[3];
    f32 scl[3];
    struct NJS_OBJ *child;
    struct NJS_OBJ *next;
} SrcNode;

typedef struct Node {
    u16 type;
    u16 unk2;
    u32 flags;
    void *model;
    f32 pos[3];
    s32 ang[3];
    f32 scl[3];
    struct Node *child;
    struct Node *next;
    u16 unk38;
    u16 unk3A;
    s32 unk3C;
    s32 unk40;
} Node;

extern Node *MdlPoolAllocPart(void);
#define fabsf __builtin_fabsf

/* copies a model tree into nodes of the map's list */
Node *func_00209740(SrcNode *src) {
    Node *head;
    Node *node;
    s32 kind;
    f32 x;
    f32 y;
    f32 z;

    head = MdlPoolAllocPart();
    node = head;
    for (;; src = src->next, node->next = MdlPoolAllocPart(), node = node->next) {
        node->type = 1;
        node->unk2 = 0;
        node->flags = src->flags;
        node->model = src->model;
        node->pos[0] = src->pos[0];
        node->pos[1] = src->pos[1];
        node->pos[2] = src->pos[2];
        node->ang[0] = src->ang[0];
        node->ang[1] = src->ang[1];
        node->ang[2] = src->ang[2];
        node->scl[0] = src->scl[0];
        node->scl[1] = src->scl[1];
        node->scl[2] = src->scl[2];
        node->unk3C = 0;
        node->unk40 = 0;
        node->child = NULL;
        node->next = NULL;
        node->unk38 = 0;
        node->unk3A = 0;
        kind = 0;
        if ((node->ang[0] & 0xFFFF) < 16) {
            kind = 1;
        }
        if ((node->ang[1] & 0xFFFF) < 16) {
            kind++;
        }
        if ((node->ang[2] & 0xFFFF) < 16) {
            kind++;
        }
        if (kind == 3) {
            node->flags |= 4;
        }
        x = node->scl[0];
        y = node->scl[1];
        z = node->scl[2];
        kind = 0;
        if (fabsf(x - 1.0f) < 0.01f) {
            x = 1.0f;
            kind = 1;
        }
        if (fabsf(y - 1.0f) < 0.01f) {
            y = 1.0f;
            kind++;
        }
        if (fabsf(z - 1.0f) < 0.01f) {
            kind++;
        }
        if (kind == 3) {
            node->flags |= 4;
        } else {
            node->flags &= ~4;
        }
        if (x == y) {
            node->unk38 &= 0xFFFE;
        } else {
            node->unk38 |= 1;
        }
        if (src->child != NULL) {
            node->child = func_00209740(src->child);
        }
        if (src->next == NULL) {
            break;
        }
    }
    return head;
}
