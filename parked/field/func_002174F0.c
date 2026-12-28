/* score 60 - near miss */
#include "common.h"

typedef struct  {
    u8 pad0[4];
    s16 *keys;
    u8 padC[0xC];
    f32 depth;
} S2174F0Model;
typedef struct S2174F0Node {
    u16 flags;
    u16 pad2;
    s32 skip;
    S2174F0Model *model;
    u8 rotation[4];
    u8 scaleKey[8];
    u8 scale[0xC];
    u8 position[0xC];
    struct S2174F0Node *child;
    struct S2174F0Node *next;
    u16 command;
    u16 pad3A;
    f32 u;
    f32 v;
} S2174F0Node;
extern s32 (*D_0023AF28[2])(f32 *, f32);
extern u8 D_0023AF10;
extern s8 D_0023AF12;
extern u16 D_0023AF1C;
extern S2174F0Node *D_0023AF50;
extern f32 D_0023AF60;
extern f32 D_0023AF64;
extern void func_00217490(S2174F0Node *);
extern void func_002148B0(u8 *);
extern void func_00214658(u8 *);
extern void func_00214698(u8 *);
extern void func_002146B8(u8 *);
extern void func_0021AE98(s16 *, f32, f32);
extern void func_0021A5E8(S2174F0Model *);

void func_002174F0(S2174F0Node *node) {
    S2174F0Node **new_var;
    S2174F0Model *model;
    s32 skip;
    s32 pushed;
    do {
        if (node->flags & 0x1000) {
            func_00217490(node);
            break;
        }
        func_002148B0(node->scaleKey);
        pushed = 0;
        D_0023AF50 = node;
        (*((s32 (**)(void)) 0x10087C))();
        skip = node->skip;
        D_0023AF1C = node->command;
        if (!(skip & 1)) {
            func_00214658(((u8 *) node) + 0xC);
        }
        if (!(skip & 2)) {
            func_00214698(((u8 *) node) + 0x18);
        }
        do {
        }
        while (0);
        if (!(skip & 4)) {
            D_0023AF10++;
            pushed = 1;
            func_002146B8(((u8 *) node) + 0x24);
        }
        model = node->model;
//{
        D_0023AF60 = node->u;
        D_0023AF64 = node->v;
//|
        D_0023AF64 = node->v;
        D_0023AF60 = node->u;
//}
//{
        if (((u16) D_0023AF1C) & 0x80) {
//|
        if (D_0023AF1C & 0x80) {
//|
        if (*(volatile u16 *) &D_0023AF1C & 0x80) {
//|
        if (((s16) D_0023AF1C) & 0x80) {
//}
            new_var = &node;
            if ((model != 0) && (model->keys != 0)) {
                func_0021AE98(node->model->keys, (*new_var)->u, node->v);
                model = node->model;
            }
        }
        do {
            if ((!(skip & 8)) && (model != 0)) {
                if (((model->depth == 0.0f) || (D_0023AF12 == 0)) || (D_0023AF28[D_0023AF10 & 1]((f32 *) (((u8 *) model) + 8), model->depth) != 0)) {
                    s32 command = (s16) D_0023AF1C;
                    if (((command == 0x2A) || (command == 0x3A)) || (command == 0x22)) {
                        (*((void (**)(s32)) 0x100594))(0x40200000);
                        func_0021A5E8(model);
                        (*((void (**)(s32)) 0x100594))(0x40200000);
                    } else {
                        func_0021A5E8(model);
                    }
                }
            }
        }
        while (0);
        do {
        }
        while (0);
        if ((!(skip & 0x10)) && (node->child != 0)) {
            func_002174F0(node->child);
        }
        D_0023AF10 -= pushed;
        (*((s32 (**)(void)) 0x10080C))();
        node = node->next;
    }
    while (node != 0);
}
