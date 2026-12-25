#include "common.h"


typedef struct Node {
    u32 flags;
    s32 model;
    f32 position[3];
    s32 angle[3];
    f32 scale[3];
    struct Node *child;
    struct Node *sibling;
} Node;

extern s32 func_00122D90(s32 i);

/* Draws a chain of model nodes, choosing the draw routine for each. */
void func_0012B570(Node *node, s32 i) {
    (*(void (**)(void))0x10087C)();
    (*(void (**)(s32, f32, f32, f32))0x100A74)(0, node->position[0], node->position[1], node->position[2]);
    (*(void (**)(s32, s32, s32, s32))0x100920)(0, node->angle[0], node->angle[1], node->angle[2]);
    (*(void (**)(s32, f32, f32, f32))0x100938)(0, node->scale[0], node->scale[1], node->scale[2]);
    if (func_00122D90(i) == 0) {
        (*(void (**)(s32))0x10046C)(node->model);
    } else {
        (*(void (**)(s32))0x103300)(node->model);
    }
    (*(void (**)(void))0x10080C)();
    if (node->sibling != 0) {
        func_0012B570(node->sibling, i + 16);
    }
}

/* Draws a tree of model nodes, by one of two draw routines. */
void func_0012B660(s32 other, Node *node) {
    (*(void (**)(void))0x10087C)();
    (*(void (**)(s32, f32, f32, f32))0x100A74)(0, node->position[0], node->position[1], node->position[2]);
    (*(void (**)(s32, s32, s32, s32))0x100920)(0, node->angle[0], node->angle[1], node->angle[2]);
    (*(void (**)(s32, f32, f32, f32))0x100938)(0, node->scale[0], node->scale[1], node->scale[2]);
    if (node->model != 0 && !(node->flags & 8)) {
        if (other == 0) {
            (*(void (**)(s32))0x10046C)(node->model);
        } else {
            (*(void (**)(s32))0x103300)(node->model);
        }
    }
    if (node->child != 0) {
        func_0012B660(other, node->child);
    }
    (*(void (**)(void))0x10080C)();
    if (node->sibling != 0) {
        func_0012B660(other, node->sibling);
    }
}
