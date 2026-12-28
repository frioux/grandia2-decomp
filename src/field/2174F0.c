#include "common.h"
#include "field_node.h"

extern s32 (*D_0023AF28[2])(f32 *, f32);
extern u8 D_0023AF10;
extern s8 D_0023AF12;
extern u16 D_0023AF1C;
extern FieldNode *D_0023AF50;
extern f32 D_0023AF60;
extern f32 D_0023AF64;
extern void FieldNodeDrawCulled(FieldNode *);
extern void func_002148B0(u8 *);
extern void func_0021AE98(s16 *, f32, f32);
extern void func_0021A5E8(FieldNodeModel *);

void FieldNodeDraw(FieldNode *node) {
    FieldNodeModel *model;
    s32 skip;
    s32 pushed;
    do {
        if (node->flags & FIELD_NODE_BOUNDS) {
            FieldNodeDrawCulled(node);
            break;
        }
        func_002148B0((u8 *) node->pos + 4);
        pushed = 0;
        D_0023AF50 = node;
        (*((s32 (**)(void)) 0x10087C))();
        skip = node->state;
        D_0023AF1C = node->command;
        if (!(skip & 1)) {
            FieldNodeTranslate(node->pos);
        }
        if (!(skip & 2)) {
            FieldNodeRotate(node->angle);
        }
        if (!(skip & 4)) {
            D_0023AF10++;
            pushed = 1;
            FieldNodeScale(node->scale);
        }
        {
            f32 u = node->scrollU;
            f32 v = node->scrollV;
            D_0023AF60 = u;
            D_0023AF64 = v;
        }
        if (((u16) D_0023AF1C) & 0x80) {
            if (node->u.model != 0 && node->u.model->keys != 0) {
                func_0021AE98(node->u.model->keys, D_0023AF60, D_0023AF64);
            }
        }
        model = node->u.model;
        do {
            if ((!(skip & 8)) && (model != 0)) {
                if (((model->radius == 0.0f) || (D_0023AF12 == 0)) || (D_0023AF28[D_0023AF10 & 1](model->centre, model->radius) != 0)) {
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
        while (0);      /* matching quirk */
        do {
        }
        while (0);      /* matching quirk */
        if ((!(skip & 0x10)) && (node->child != 0)) {
            FieldNodeDraw(node->child);
        }
        D_0023AF10 -= pushed;
        (*((s32 (**)(void)) 0x10080C))();
        node = node->next;
    }
    while (node != 0);
}
