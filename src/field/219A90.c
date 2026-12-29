#include "common.h"
#include "slots.h"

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
extern u8 *gFldPointLights;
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
        njCnkSetEasyLightIntensity(scale + (D_0023AF1E * 0.333f), D_0023AF38);
        njCnkSetEasyLight(D_00249458->position[0], D_00249458->position[1], D_00249458->position[2]);
        if (0.0f < D_0023AF34) {
            v = (f32 *) (gFldPointLights + 0x78);
        } else {
            v = (f32 *) (gFldPointLights + 0x30);
        }
        {
            f32 x = *(v++);
            f32 y = *(v++);
            njCnkSetEasyLightColor(x, y, *v);
        }
        return;
    }
    njPushMatrixEx();
    count = 1;
    njUnitMatrix(0);
    {
        S219AF8Camera *camera;
        camera = D_00249458;
        njCnkSetEasyMultiLightColor(1, scale * ((f32 *) gFldPointLights)[30], scale * ((f32 *) gFldPointLights)[31], scale * ((f32 *) gFldPointLights)[32]);
        njCnkSetEasyMultiLightVector(camera->position[0], camera->position[1], camera->position[2]);
    }
    njCnkSetEasyMultiLightSwitch(1, 1);
    if (D_0023AF5C != 0) {
        item = D_0023AF5C;
        matrix = 2;
        do {
            S219AF8Part *part = &((S219AF8Model *) gFldPointLights)->parts[item->part];
            count++;
            njCnkSetEasyMultiLightPoint(matrix, item->x, item->y, item->z);
            njCnkSetEasyMultiLightRange(matrix, part->ry, part->rx);
            njCnkSetEasyMultiLightColor(matrix, item->scale[0] * item->angle, item->scale[1] * item->angle, item->scale[2] * item->angle);
            njCnkSetEasyMultiLightSwitch(matrix, 1);
            item = item->next;
            matrix++;
            if (matrix >= 5) {
                break;
            }
        }
        while (item != 0);
    }
    njCnkSetEasyMultiLight(count);
    njCnkSetEasyMultiLightMatrices();
    njPopMatrixEx();
}
