/* score 190 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct S21A170Node {
    u8 pad0[2];
    s16 index;
    f32 pos[3];
    u8 pad10[0xC];
    f32 strength;
    u8 pad20[8];
    f32 offset[3];
    u8 pad34[4];
    struct S21A170Node *next;
} S21A170Node;
typedef struct  {
    u8 pad0[0x1C];
    f32 radius;
    f32 size;
    u8 pad24[0x24];
} S21A170Body;
extern u8 *D_0024945C;
extern s16 D_0023AF1E;
extern s16 D_0023AF20;
extern s8 D_0023AF16;
extern f32 D_0023AF34;
extern S21A170Node *D_0023AF5C;

void func_0021A170(void) {
    S21A170Node *node;
    u8 *scene;
    S21A170Body *body;
    f32 scale;
    s32 lit;
    s32 i;
    (*((void (**)(s32, s32)) 0x10338C))(0, 0);
    scene = D_0024945C;
    lit = scene[0x53] & 1;
    scale = D_0023AF34 * ((4 - D_0023AF16) * 0.25f);
    (*((void (**)(s32, f32, f32, f32)) 0x10336C))(1, scale * (*((f32 *) (scene + 0x78))), scale * (*((f32 *) (scene + 0x7C))), scale * (*((f32 *) (scene + 0x7C))));
    if (D_0023AF1E != 0) {
        (*((void (**)(s32, s32)) 0x10337C))(1, 1);
        (*((void (**)(s32, f32)) 0x103380))(1, D_0023AF1E * 0.333f);
        (*((void (**)(s32, f32)) 0x103368))(1, 1.0f);
        (*((void (**)(s32)) 0x10335C))(D_0023AF20);
    } else {
        (*((void (**)(s32, s32)) 0x10337C))(1, 0);
    }
    if (D_0023AF5C != 0) {
        node = D_0023AF5C;
        for (i = 2; i < 5; i++) {
            body = ((S21A170Body *) (D_0024945C + 8)) + node->index;
            (*((void (**)(s32, s32)) 0x10338C))(i, 1);
            (*((void (**)(s32, f32, f32, f32)) 0x103374))(i, node->pos[0], node->pos[1], node->pos[2]);
            (*((void (**)(s32, f32, f32)) 0x103378))(i, body->radius, body->size);
            (*((void (**)(s32, f32, f32, f32)) 0x10336C))(i, node->strength * node->offset[0], node->strength * node->offset[1], node->strength * node->offset[2]);
            if (D_0023AF1E != 0) {
                (*((void (**)(s32, s32)) 0x10337C))(i, 1);
                (*((void (**)(s32, f32)) 0x103380))(i, D_0023AF1E * 0.333f);
                (*((void (**)(s32)) 0x10335C))(D_0023AF20);
            } else {
                (*((void (**)(s32, s32)) 0x10337C))(i, 0);
                node = node->next;
            }
            if (node == 0) {
                do {
                    break;
                }
                while (0);
            }
        }
    }
    (*((s32 (**)(void)) 0x10087C))();
    (*((void (**)(s32)) 0x100A98))(0);
    (*((void (**)(s32, s32)) 0x10338C))(1, 0);
    (*((void (**)(void)) 0x103370))();
    (*((s32 (**)(void)) 0x10080C))();
    if (lit != 0) {
        (*((void (**)(s32, s32)) 0x10338C))(1, 1);
    }
}
