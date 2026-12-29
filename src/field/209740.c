#include "common.h"
#include "ninja.h"

#define NODE_NO_SCALE 4

/* FieldNode of field_node.h; the order of the stores needs these types */
typedef struct FieldNode {
    u16 flags;
    u16 pad2;
    u32 state;
    void *model;
    f32 pos[3];
    s32 angle[3];
    f32 scale[3];
    struct FieldNode *child;
    struct FieldNode *next;
    u16 command;
    u16 pad3A;
    f32 scrollU;
    u8 *scrollV;
} FieldNode;

#define fabsf __builtin_fabsf

extern FieldNode *MdlPoolAllocPart(void);

/* copies a model tree into nodes of the map's list */
FieldNode *func_00209740(NJS_OBJECT *src) {
    FieldNode *head;
    FieldNode *node;
    s32 kind;
    f32 x;
    f32 y;
    f32 z;

    head = MdlPoolAllocPart();
    node = head;
    for (;; src = src->sibling, node->next = MdlPoolAllocPart(), node = node->next) {
        node->flags = 1;
        node->pad2 = 0;
        node->state = src->evalflags;
        node->model = src->model;
        node->pos[0] = src->pos.x;
        node->pos[1] = src->pos.y;
        node->pos[2] = src->pos.z;
        node->angle[0] = src->ang[0];
        node->angle[1] = src->ang[1];
        node->angle[2] = src->ang[2];
        node->scale[0] = src->scl.x;
        node->scale[1] = src->scl.y;
        node->scale[2] = src->scl.z;
        node->scrollU = 0.0f;
        node->scrollV = NULL;
        node->child = NULL;
        node->next = NULL;
        node->command = 0;
        node->pad3A = 0;
        kind = 0;
        if ((node->angle[0] & 0xFFFF) < 16) {
            kind = 1;
        }
        if ((node->angle[1] & 0xFFFF) < 16) {
            kind++;
        }
        if ((node->angle[2] & 0xFFFF) < 16) {
            kind++;
        }
        if (kind == 3) {
            node->state |= NODE_NO_SCALE;
        }
        x = node->scale[0];
        y = node->scale[1];
        z = node->scale[2];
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
            node->state |= NODE_NO_SCALE;
        } else {
            node->state &= ~NODE_NO_SCALE;
        }
        if (x == y) {
            node->command &= 0xFFFE;
        } else {
            node->command |= 1;
        }
        if (src->child != NULL) {
            node->child = func_00209740(src->child);
        }
        if (src->sibling == NULL) {
            break;
        }
    }
    return head;
}
