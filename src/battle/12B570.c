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

typedef struct {
    u8 pad0[0x14];
    f32 x;                  /* +0x14 */
    u8 pad18[4];
    f32 z;                  /* +0x1C */
    f32 toX;                /* +0x20 */
    f32 toY;
    f32 toZ;                /* +0x28 */
} View0012B768;

typedef struct {
    s32 angle;
    s32 spread;             /* +0x4 */
    s32 height;             /* +0x8 */
    u8 area[0x20];
} Range0012B768;

extern View0012B768 D_001656E8;
extern s32 func_00123278(void *, s32);
extern void func_0012B660(s32, Node *);

/* Draws the parts of the stage that the camera can see. */
void func_0012B768(Node *part, Range0012B768 *range) {
    s32 angle;
    s32 lit;
    s32 distance;
    s32 rise;

    angle = ((s32)((*(f32 (**)(f32, f32))0x10190C)(D_001656E8.toX, D_001656E8.toZ) * 65536.0 / 6.283184) - range->angle) & 0xFFFF;
    if (angle <= range->spread) {
        distance = (s32)((*(f32 (**)(f32, f32))0x10190C)((*(f32 (**)(f32))0x100A4C)(D_001656E8.toX * D_001656E8.toX + D_001656E8.toZ * D_001656E8.toZ), D_001656E8.toY) * 65536.0 / 6.283184);
        if (distance >= range->height) {
            rise = (s32)((*(f32 (**)(f32, f32))0x10190C)(D_001656E8.toX - D_001656E8.x, D_001656E8.toZ - D_001656E8.z) * 65536.0 / 6.283184);
            if (((rise - (range->angle + range->spread / 2) + 0x2800) & 0xFFFF) <= 0x5000) {
                goto next;
            }
        }
    }
    lit = func_00123278(range, 0);
    (*(void (**)(void))0x10087C)();
    (*(void (**)(s32, f32, f32, f32))0x100A74)(0, part->position[0], part->position[1], part->position[2]);
    (*(void (**)(s32, s32, s32, s32))0x100920)(0, part->angle[0], part->angle[1], part->angle[2]);
    (*(void (**)(s32, f32, f32, f32))0x100938)(0, part->scale[0], part->scale[1], part->scale[2]);
    if (part->model != NULL && !(part->flags & 8)) {
        if (lit == 0) {
            (*(void (**)(s32))0x10046C)(part->model);
        } else {
            (*(void (**)(s32))0x103300)(part->model);
        }
    }
    if (part->child != 0) {
        func_0012B660(lit, part->child);
    }
    (*(void (**)(void))0x10080C)();
next:
    if (part->sibling != NULL) {
        func_0012B768(part->sibling, range + 1);
    }
}
