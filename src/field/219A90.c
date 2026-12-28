#include "common.h"

extern void func_00219AF8();
extern void func_00219D98(s32);
extern void func_0021A170(s32);

void func_00219A90(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = arg0 & 6;
    if (temp_s0 == 0) {
        func_00219AF8(arg1);
    }
    if (temp_s0 == 2) {
        func_00219D98(arg1);
    }
    if (temp_s0 == 4) {
        func_0021A170(arg1);
    }
}

typedef struct  {
    u8 pad0[0x44];
    f32 position[3];
} S219AF8Camera;
typedef struct S219AF8Item {
    u8 pad0[2];
    s16 part;
    f32 x;
    f32 y;
    f32 z;
    u8 padC[0xC];
    f32 angle;
    u8 pad20[8];
    f32 scale[3];
    u8 pad34[4];
    struct S219AF8Item *next;
} S219AF8Item;
typedef struct  {
    u8 pad0[0x1C];
    f32 ry;
    f32 rx;
    u8 pad24[0x24];
} S219AF8Part;
typedef struct  {
    u8 pad0[8];
    S219AF8Part parts[1];
} S219AF8Model;
extern S219AF8Camera *D_00249458;
extern u8 *D_0024945C;
extern s8 D_0023AF16;
extern s16 D_0023AF1E;
extern f32 D_0023AF34;
extern f32 D_0023AF38;
extern S219AF8Item *D_0023AF5C;

void func_00219AF8(void) {
    f32 scale;
    s32 matrix;
    s32 count;
    S219AF8Item *item;
    scale = D_0023AF34 * ((4 - D_0023AF16) * 0.25f);
    if (D_0023AF5C == 0) {
        f32 *v;
        (*((void (**)(f32, f32)) 0x1004E0))(scale + (D_0023AF1E * 0.333f), D_0023AF38);
        (*((void (**)(f32, f32, f32)) 0x1004D8))(D_00249458->position[0], D_00249458->position[1], D_00249458->position[2]);
        if (0.0f < D_0023AF34) {
            v = (f32 *) (D_0024945C + 0x78);
        } else {
            v = (f32 *) (D_0024945C + 0x30);
        }
        {
            f32 x = *(v++);
            f32 y = *(v++);
            (*((void (**)(f32, f32, f32)) 0x1004DC))(x, y, *v);
        }
        return;
    }
    (*((s32 (**)(void)) 0x10087C))();
    count = 1;
    (*((void (**)(s32)) 0x100A98))(0);
    {
        S219AF8Camera *camera;
        camera = D_00249458;
        (*((void (**)(s32, f32, f32, f32)) 0x1004EC))(1, scale * ((f32 *) D_0024945C)[30], scale * ((f32 *) D_0024945C)[31], scale * ((f32 *) D_0024945C)[32]);
        (*((void (**)(f32, f32, f32)) 0x100500))(camera->position[0], camera->position[1], camera->position[2]);
    }
    (*((void (**)(s32, s32)) 0x1004FC))(1, 1);
    if (D_0023AF5C != 0) {
        item = D_0023AF5C;
        matrix = 2;
        do {
            S219AF8Part *part = &((S219AF8Model *) D_0024945C)->parts[item->part];
            count++;
            (*((void (**)(s32, f32, f32, f32)) 0x1004F4))(matrix, item->x, item->y, item->z);
            (*((void (**)(s32, f32, f32)) 0x1004F8))(matrix, part->ry, part->rx);
            (*((void (**)(s32, f32, f32, f32)) 0x1004EC))(matrix, item->scale[0] * item->angle, item->scale[1] * item->angle, item->scale[2] * item->angle);
            (*((void (**)(s32, s32)) 0x1004FC))(matrix, 1);
            item = item->next;
            matrix++;
            if (matrix >= 5) {
                break;
            }
        }
        while (item != 0);
    }
    (*((void (**)(s32)) 0x1004E8))(count);
    (*((void (**)(void)) 0x1004F0))();
    (*((void (**)(void)) 0x10080C))();
}
