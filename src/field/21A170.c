#include "common.h"
#include "slots.h"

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
extern u8 *gFldPointLights;
extern s16 gModelSpecularLevel;
extern s16 gModelSpecularMode;
extern s8 gModelLightDimStep;
extern f32 gFldLightDiffuseIntensity;
extern S21A170Node *gModelLightList;

void FldPointLightApplyGa(void) {
    S21A170Node *node;
    u8 *scene;
    S21A170Body *body;
    f32 scale;
    s32 lit;
    s32 i;
    njCnkSetGaMultiLightSwitch(0, 0);
    scene = gFldPointLights;
    lit = scene[0x53] & 1;
    scale = gFldLightDiffuseIntensity * ((4 - gModelLightDimStep) * 0.25f);
    njCnkSetGaMultiLightColor(1, scale * (*((f32 *) (scene + 0x78))), scale * (*((f32 *) (scene + 0x7C))), scale * (*((f32 *) (scene + 0x7C))));
    if (gModelSpecularLevel != 0) {
        njCnkSetGaMultiLightSpecular(1, 1);
        njCnkSetGaMultiLightSpecularIntensity(1, gModelSpecularLevel * 0.333f);
        njCnkSetGaMultiLightAlpha(1, 1.0f);
        SpecSetExponent(gModelSpecularMode);
    } else {
        njCnkSetGaMultiLightSpecular(1, 0);
    }
    if (gModelLightList != 0) {
        node = gModelLightList;
                for (i = 2; i < 5 && node != 0; i++) {
            body = ((S21A170Body *) (gFldPointLights + 8)) + node->index;
            njCnkSetGaMultiLightSwitch(i, 1);
            njCnkSetGaMultiLightPoint(i, node->pos[0], node->pos[1], node->pos[2]);
            njCnkSetGaMultiLightRange(i, body->radius, body->size);
            njCnkSetGaMultiLightColor(i, node->strength * node->offset[0], node->strength * node->offset[1], node->strength * node->offset[2]);
            if (gModelSpecularLevel != 0) {
                njCnkSetGaMultiLightSpecular(i, 1);
                njCnkSetGaMultiLightSpecularIntensity(i, gModelSpecularLevel * 0.333f);
                SpecSetExponent(gModelSpecularMode);
            } else {
                njCnkSetGaMultiLightSpecular(i, 0);
            }
            node = node->next;
        }
    }
    njPushMatrixEx();
    njUnitMatrix(0);
    njCnkSetGaMultiLightSwitch(1, 0);
    njCnkSetGaMultiLightMatrices();
    (*((s32 (**)(void)) njPopMatrixExSlot))();
    if (lit != 0) {
        njCnkSetGaMultiLightSwitch(1, 1);
    }
}
