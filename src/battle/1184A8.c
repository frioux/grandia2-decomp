#include "common.h"

typedef struct {
    u8 pad0[8];
    f32 position[3];
    f32 radius;
} Hit001184A8;

typedef struct Node001184A8 {
    s32 flags;
    Hit001184A8 *hit;
    u8 pad8[0x24];
    struct Node001184A8 *child;
    struct Node001184A8 *next;
} Node001184A8;

f32 *func_001184A8(Node001184A8 *node, f32 *out) {
    f32 origin[3];

    (*(void (**)(void))0x10087C)();
    (*(void (**)(s32, Node001184A8 *, s32))0x1004BC)(0, node, 0);
    if (node->hit != 0) {
        (*(void (**)(s32, f32 *, f32 *))0x100414)(0, node->hit->position, out);
        out += 3;
        if (node->flags & 8) {
            *out = 0.0f;
        } else {
            *out = node->hit->radius;
        }
    } else {
        origin[0] = origin[1] = origin[2] = 0.0f;
        (*(void (**)(s32, f32 *, f32 *))0x100414)(0, origin, out);
        out += 3;
        *out = 0.0f;
    }
    out++;
    if (node->child != 0) {
        out = func_001184A8(node->child, out);
    }
    (*(void (**)(void))0x10080C)();
    if (node->next != 0) {
        out = func_001184A8(node->next, out);
    }
    return out;
}
