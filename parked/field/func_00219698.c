/* score 705 - near miss, registers or instruction order differ */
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
extern S219AF8Camera *gFldLightViewList;
extern u8 *gFldPointLights;
extern s8 gModelLightDimStep;
extern s16 gModelSpecularLevel;
extern f32 gFldLightDiffuseIntensity;
extern f32 gFldLightAmbientIntensity;
extern S219AF8Item *gModelLightList;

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
    scale = gFldLightDiffuseIntensity * ((4 - gModelLightDimStep) * 0.25f);
    src = (S219698Source *) (gFldPointLights + 0x50);
    dir = (f32 *) gFldPointLights;
    visible = ((u8 *) dir)[0x53] & 1;
    njCnkSetEasyLightIntensity(scale, gFldLightAmbientIntensity);
    njCnkSetEasyLightColor(dir[30], dir[31], dir[32]);
    x = src->scale[0] * scale;
    y = src->scale[1] * scale;
    z = src->scale[2] * scale;
    njCnkSetEasyMultiLightColor(1, x, y, z);
    njCnkSetGaMultiLightColor(1, x, y, z);
    count = 1;
    if (gModelLightList != 0) {
        njPushMatrixEx();
        count = 0x6C;
        matrix = 2;
        njUnitMatrix(0);
        {
            S219AF8Camera *camera = gFldLightViewList;
            x = *((f32 *) (((u8 *) camera) + 0x68));
            y = *((f32 *) (((u8 *) camera) + count));
            z = *((f32 *) (((u8 *) camera) + 0x70));
            njCnkSetEasyMultiLightColor(1, x * scale, y * scale, z * scale);
            njCnkSetEasyMultiLightVector(camera->position[0], camera->position[1], camera->position[2]);
        }
        njCnkSetEasyMultiLightSwitch(1, 1);
        item = gModelLightList;
        if (item != 0) {
            do {
                S219AF8Part *part = &((S219AF8Model *) gFldPointLights)->parts[item->part];
                count++;
                njCnkSetEasyMultiLightPoint(matrix, item->x, item->y, item->z);
                njCnkSetEasyMultiLightRange(matrix, part->ry, part->rx);
                angle = item->angle;
                x = item->scale[0];
                y = item->scale[1];
                z = item->scale[2];
                njCnkSetEasyMultiLightColor(matrix, x * angle, y * angle, z * angle);
                njCnkSetEasyMultiLightSwitch(matrix, 1);
                matrix++;
                if (matrix >= 5) {
                    break;
                }
                item = item->next;
            }
            while (item != 0);
        }
        njCnkSetEasyMultiLight(count);
        matrix = 2;
        njCnkSetEasyMultiLightMatrices();
        njPopMatrixEx();
        item = gModelLightList;
        if (item != 0) {
            do {
                S219AF8Part *part = &((S219AF8Model *) gFldPointLights)->parts[item->part];
                njCnkSetGaMultiLightPoint(matrix, item->x, item->y, item->z);
                njCnkSetGaMultiLightRange(matrix, part->ry, part->rx);
                angle = item->angle;
                x = item->scale[0];
                y = item->scale[1];
                z = item->scale[2];
                njCnkSetGaMultiLightColor(matrix, x * angle, y * angle, z * angle);
                njCnkSetGaMultiLightSwitch(matrix, 1);
                matrix++;
                if (matrix >= 5) {
                    break;
                }
                item = item->next;
            }
            while (item != 0);
        }
    } else {
        njCnkSetEasyLight((*gFldLightViewList).position[0], gFldLightViewList->position[1], gFldLightViewList->position[2]);
    }
    njPushMatrixEx();
    njUnitMatrix(0);
    njCnkSetGaMultiLightSwitch(1, 0);
    njCnkSetGaMultiLightMatrices();
    njPopMatrixEx();
    if (visible) {
        njCnkSetGaMultiLightSwitch(1, 1);
    }
}
