#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} S218E68Vec;

typedef struct {
    u8 pad0[3];
    u8 flags;
    u8 pad4[0xC];
    f32 position[3];
    u8 pad1C[0xC];
    f32 scale[3];
} S218E68Source;

extern u8 *gFldLightViewList;
extern u8 *gFldPointLights;
extern f32 gLightSpecThreshold[3];
extern f32 gLightSpecOffset[3];
extern f32 gFldLightDiffuseIntensity;
extern f32 gFldLightAmbientIntensity;
extern f32 gFldLightColorR;
extern f32 gFldLightColorG;
extern f32 gFldLightColorB;
extern void MtxTransformFull(S218E68Vec *, S218E68Vec *);

void FldPointLightApplyGlobal(void) {
    S218E68Vec v;
    S218E68Source *src;
    f32 x;
    f32 y;
    f32 z;
    f32 *camera;

    src = (S218E68Source *)(gFldPointLights + 0x50);
    v.x = src->position[0];
    v.y = src->position[1];
    v.z = src->position[2];
    v.w = 0.0f;
    MtxTransformFull(&v, &v);
    y = v.y;
    z = v.z;
    njCnkSetEasyLight(v.x, y, z);
    njCnkSetEasyLightIntensity(gFldLightDiffuseIntensity, gFldLightAmbientIntensity);
    njCnkSetEasyLightColor(gFldLightColorR, gFldLightColorG, gFldLightColorB);
    x = gFldLightColorR * gFldLightAmbientIntensity;
    y = gFldLightColorG * gFldLightAmbientIntensity;
    z = gFldLightColorB * gFldLightAmbientIntensity;
    njCnkSetEasyMultiAmbient(x, y, z);
    njCnkSetSimpleMultiAmbient(x, y, z);
    njCnkSetGaMultiAmbient(x, y, z);
    camera = (f32 *)(gFldLightViewList + 0x40);
    njCnkSetEasyMultiLightVector(camera[1], camera[2], camera[3]);
    njCnkSetEasyMultiLightColor(1, src->scale[0] * gFldLightDiffuseIntensity, src->scale[1] * gFldLightDiffuseIntensity,
                                               src->scale[2] * gFldLightDiffuseIntensity);
    (*(void (**)(f32, f32, f32))njCnkSetGaMultiLightVectorSlot)(src->position[0], src->position[1], src->position[2]);
    njCnkSetGaMultiLightColor(1, src->scale[0] * gFldLightDiffuseIntensity, src->scale[1] * gFldLightDiffuseIntensity,
                                               src->scale[2] * gFldLightDiffuseIntensity);
    src = (S218E68Source *)(gFldPointLights + 0x98);
    if (src->flags & 1) {
        njCnkSetGaMultiExtraColorSwitch(1);
    } else {
        njCnkSetGaMultiExtraColorSwitch(0);
    }
    njCnkSetGaMultiExtraColor(src->scale[0], src->scale[1], src->scale[2]);
    njCnkSetEasyMultiLightMatrices();
    njCnkSetSimpleMultiLightMatrices();
    SpecSetOffset(gLightSpecOffset[0], gLightSpecOffset[1], gLightSpecOffset[2]);
    SpecSetThreshold(gLightSpecThreshold[0], gLightSpecThreshold[1], gLightSpecThreshold[2]);
    njCnkSetGaMultiLightMatrices();
}
