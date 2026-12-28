/* score 705 - near miss, registers or instruction order differ */
#include "common.h"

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

typedef struct  {
    u8 pad0[3];
    u8 flags;
    u8 pad4[0x24];
    f32 scale[3];
} S219698Source;

void func_00219698(void) {
    f32 scale;
    s32 matrix;
    s32 count;
    s32 visible;
    f32 x;
    f32 y;
    f32 z;
    f32 *dir;
    f32 angle;
    S219698Source *src;
    S219AF8Item *item;
    scale = D_0023AF34 * ((4 - D_0023AF16) * 0.25f);
    src = (S219698Source *) (D_0024945C + 0x50);
    dir = (f32 *) D_0024945C;
    visible = ((u8 *) dir)[0x53] & 1;
    (*((void (**)(f32, f32)) 0x1004E0))(scale, D_0023AF38);
    (*((void (**)(f32, f32, f32)) 0x1004DC))(dir[30], dir[31], dir[32]);
    x = src->scale[0] * scale;
    y = src->scale[1] * scale;
    z = src->scale[2] * scale;
    (*((void (**)(s32, f32, f32, f32)) 0x1004EC))(1, x, y, z);
    (*((void (**)(s32, f32, f32, f32)) 0x10336C))(1, x, y, z);
    count = 1;
    if (D_0023AF5C != 0) {
        (*((s32 (**)(void)) 0x10087C))();
        count = 0x6C;
        matrix = 2;
        (*((void (**)(s32)) 0x100A98))(0);
        {
            S219AF8Camera *camera = D_00249458;
            x = *((f32 *) (((u8 *) camera) + 0x68));
            y = *((f32 *) (((u8 *) camera) + count));
            z = *((f32 *) (((u8 *) camera) + 0x70));
            (*((void (**)(s32, f32, f32, f32)) 0x1004EC))(1, x * scale, y * scale, z * scale);
            (*((void (**)(f32, f32, f32)) 0x100500))(camera->position[0], camera->position[1], camera->position[2]);
        }
        (*((void (**)(s32, s32)) 0x1004FC))(1, 1);
        item = D_0023AF5C;
        if (item != 0) {
            do {
                S219AF8Part *part = &((S219AF8Model *) D_0024945C)->parts[item->part];
                count++;
                (*((void (**)(s32, f32, f32, f32)) 0x1004F4))(matrix, item->x, item->y, item->z);
                (*((void (**)(s32, f32, f32)) 0x1004F8))(matrix, part->ry, part->rx);
                angle = item->angle;
                x = item->scale[0];
                y = item->scale[1];
                z = item->scale[2];
                (*((void (**)(s32, f32, f32, f32)) 0x1004EC))(matrix, x * angle, y * angle, z * angle);
                (*((void (**)(s32, s32)) 0x1004FC))(matrix, 1);
                matrix++;
                if (matrix >= 5) {
                    break;
                }
                item = item->next;
            }
            while (item != 0);
        }
        (*((void (**)(s32)) 0x1004E8))(count);
        matrix = 2;
        (*((void (**)(void)) 0x1004F0))();
        (*((void (**)(void)) 0x10080C))();
        item = D_0023AF5C;
        if (item != 0) {
            do {
                S219AF8Part *part = &((S219AF8Model *) D_0024945C)->parts[item->part];
                (*((void (**)(s32, f32, f32, f32)) 0x103374))(matrix, item->x, item->y, item->z);
                (*((void (**)(s32, f32, f32)) 0x103378))(matrix, part->ry, part->rx);
                angle = item->angle;
                x = item->scale[0];
                y = item->scale[1];
                z = item->scale[2];
                (*((void (**)(s32, f32, f32, f32)) 0x10336C))(matrix, x * angle, y * angle, z * angle);
                (*((void (**)(s32, s32)) 0x10338C))(matrix, 1);
                matrix++;
                if (matrix >= 5) {
                    break;
                }
                item = item->next;
            }
            while (item != 0);
        }
    } else {
        (*((void (**)(f32, f32, f32)) 0x1004D8))((*D_00249458).position[0], D_00249458->position[1], D_00249458->position[2]);
    }
    (*((s32 (**)(void)) 0x10087C))();
    (*((void (**)(s32)) 0x100A98))(0);
    (*((void (**)(s32, s32)) 0x10338C))(1, 0);
    (*((void (**)(void)) 0x103370))();
    (*((void (**)(void)) 0x10080C))();
    if (visible) {
        (*((void (**)(s32, s32)) 0x10338C))(1, 1);
    }
}
