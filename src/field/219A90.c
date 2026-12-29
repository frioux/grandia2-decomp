#include "common.h"
#include "slots.h"

extern void FldPointLightApplyEasy();
extern void FldPointLightApplySimple(s32);
extern void FldPointLightApplyGa(s32);

void FldPointLightApplyToModel(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = arg0 & 6;
    if (temp_s0 == 0) {
        FldPointLightApplyEasy(arg1);
    }
    if (temp_s0 == 2) {
        FldPointLightApplySimple(arg1);
    }
    if (temp_s0 == 4) {
        FldPointLightApplyGa(arg1);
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
extern S219AF8Camera *gFldLightViewList;
extern u8 *gFldPointLights;
extern s8 gModelLightDimStep;
extern s16 gModelSpecularLevel;
extern f32 gFldLightDiffuseIntensity;
extern f32 gFldLightAmbientIntensity;
extern S219AF8Item *gModelLightList;

void FldPointLightApplyEasy(void) {
    f32 scale;
    s32 matrix;
    s32 count;
    S219AF8Item *item;
    scale = gFldLightDiffuseIntensity * ((4 - gModelLightDimStep) * 0.25f);
    if (gModelLightList == 0) {
        f32 *v;
        njCnkSetEasyLightIntensity(scale + (gModelSpecularLevel * 0.333f), gFldLightAmbientIntensity);
        njCnkSetEasyLight(gFldLightViewList->position[0], gFldLightViewList->position[1], gFldLightViewList->position[2]);
        if (0.0f < gFldLightDiffuseIntensity) {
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
        camera = gFldLightViewList;
        njCnkSetEasyMultiLightColor(1, scale * ((f32 *) gFldPointLights)[30], scale * ((f32 *) gFldPointLights)[31], scale * ((f32 *) gFldPointLights)[32]);
        njCnkSetEasyMultiLightVector(camera->position[0], camera->position[1], camera->position[2]);
    }
    njCnkSetEasyMultiLightSwitch(1, 1);
    if (gModelLightList != 0) {
        item = gModelLightList;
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
