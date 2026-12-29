/* score 685 - near miss, registers or instruction order differ */
#include "common.h"
#include "slots.h"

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
extern u8 *gFldPointLights;
extern s8 D_0023AF16;
extern s16 D_0023AF1E;
extern f32 D_0023AF34;
extern volatile f32 D_0023AF38;
extern S219AF8Item *D_0023AF5C;

typedef struct  {
    u8 pad0[2];
    s16 part;
    f32 x;
    f32 y;
    f32 z;
    f32 angle0;
    f32 angle1;
    f32 size;
    u8 pad1C[4];
    f32 from;
    f32 to;
    f32 scale[3];
} S219D98Item;
extern f32 InvSqrt(f32);

void func_00219D98(s32 mode) {
    f32 scale;
    s32 matrix;
    S219AF8Item *item;
    do {
    }
    while (0);
    scale = D_0023AF34 * ((4 - D_0023AF16) * 0.25f);
    if (mode != 2) {
        njCnkSetSimpleLightIntensity(scale, D_0023AF38);
        item = D_0023AF5C;
        if (item == 0) {
            f32 *camera;
            f32 *dir;
            njCnkSetSimpleLightIntensity(scale + (D_0023AF1E * 0.333f), D_0023AF38);
            camera = (f32 *) (((u8 *) D_00249458) + 0x40);
            njCnkSetSimpleLight(camera[1], camera[2], camera[3]);
            dir = (f32 *) gFldPointLights;
            njCnkSetSimpleLightColor(dir[30], dir[31], dir[32]);
        } else {
            f32 from = ((f32 *) item)[8];
            f32 to = ((f32 *) item)[9];
            f32 value;
            njCnkSetSimpleLight(((f32 *) item)[4], ((f32 *) item)[5], ((f32 *) item)[6]);
            if (from <= to) {
                value = ((f32 *) item)[7];
            } else {
                value = InvSqrt(from);
                value = ((f32 *) item)[7] * ((value * value) * to);
            }
            if (D_0023AF1E != 0) {
                value += D_0023AF1E * 0.333f;
            }
            njCnkSetSimpleLightIntensity(value, D_0023AF38);
            njCnkSetSimpleLightColor(((f32 *) item)[10], ((f32 *) item)[11], ((f32 *) item)[12]);
            if (D_0023AF5C != 0) {
                matrix = 2;
                do {
                    u8 *part;
                    if (item == 0) {
                        break;
                    }
                    part = (gFldPointLights + (item->part * 0x48)) + 8;
                    njCnkSetEasyMultiLightPoint(matrix, *((f32 *) (part + 4)), *((f32 *) (part + 8)), *((f32 *) (part + 0xC)));
                    njCnkSetEasyMultiLightRange(matrix, *((f32 *) (part + 0x1C)), *((f32 *) (part + 0x20)));
                    ;
                    njCnkSetEasyMultiLightColor(matrix, (*((f32 *) (part + 0x3C))) * (*((f32 *) (part + 0x24))), (*((f32 *) (part + 0x3C))) * (*((f32 *) (part + 0x28))), (*((f32 *) (part + 0x3C))) * (*((f32 *) (part + 0x2C))));
                    matrix++;
                    item = item->next;
                }
                while (matrix < 5);
            }
        }
    } else {
        f32 *camera;
        f32 *dir;
        dir = (f32 *) gFldPointLights;
        camera = (f32 *) (((u8 *) D_00249458) + 0x40);
        (*((void (**)(f32, f32, f32)) njCnkSetSimpleMultiLightColorSlot))(scale * dir[30], scale * dir[31], scale * dir[32]);
        (*((void (**)(f32, f32, f32)) njCnkSetSimpleMultiLightVectorSlot))(camera[1], camera[2], camera[3]);
        (*((void (**)(s32, s32)) njCnkSetSimpleMultiLightSwitchSlot))(1, 1);
        item = D_0023AF5C;
        if (item != 0) {
            matrix = 2;
            do {
                S219AF8Part *part = &((S219AF8Model *) gFldPointLights)->parts[item->part];
                f32 angle;
                (*((void (**)(s32, f32, f32, f32)) njCnkSetSimpleMultiLightPointSlot))(matrix, item->x, item->y, item->z);
                (*((void (**)(s32, f32, f32)) njCnkSetSimpleMultiLightRangeSlot))(matrix, part->ry, part->rx);
                angle = item->angle;
                (*((void (**)(s32, f32, f32, f32)) njCnkSetSimpleMultiLightColorSlot))(matrix, angle * item->scale[0], angle * item->scale[1], angle * item->scale[2]);
                (*((void (**)()) njCnkSetSimpleMultiLightSwitchSlot))(matrix, 1, item);
                item = item->next;
                matrix++;
                if (matrix >= 5) {
                    break;
                }
            }
            while (item != 0);
        }
        (*((void (**)(void)) njPushMatrixExSlot))();
        njUnitMatrix(0);
        njCnkSetSimpleMultiLightMatrices();
        njPopMatrixEx();
    }
}
