#include "common.h"
#include "slots.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} S249470;
typedef struct  {
    u8 pad0[0x2C];
} S218CE8Pad;
typedef struct  {
    u8 pad0[3];
    u8 flags;
    u8 pad4[0x24];
    f32 unk28;
    u8 pad2C[0x10];
    f32 unk3C;
} S218CE8Light;
typedef struct  {
    u8 pad0[0x30];
    f32 color[3];
    u8 pad3C[8];
    f32 intensity;
} S218CE8;
extern S218CE8 *gFldPointLights;
extern S249470 gLightSpecOffset;
extern S249470 gLightSpecThreshold;
extern f32 gFldLightColorB;
extern f32 gFldLightColorR;
extern f32 gFldLightColorG;
extern f32 D_0023AF3C;
extern f32 gFldLightAmbientIntensity;
extern f32 gFldLightDiffuseIntensity;
extern u8 gModelPointLightsApplied;
extern void FldPointLightBuildViewList(void);
extern void FldPointLightApplyGlobal(void);

void FldPointLightSetupRender(void) {
    S218CE8Light *light;
    f32 *q;
    func_002574C8(gFldPointLights->color[0] * gFldPointLights->intensity, gFldPointLights->color[1] * gFldPointLights->intensity, gFldPointLights->color[2] * gFldPointLights->intensity);
    njCnkSetEasyMultiLight(4);
    njCnkSetSimpleMultiLight(4);
    func_0025DC70();
    njCnkSetGaMultiLightNum(4);
    njCnkSetGaMultiExtraColorSwitch(1);
    func_0025E0B8(0);
    q = &gLightSpecOffset.x;
    q++;
    SpecSetOffset(gLightSpecOffset.x, *(q++), *q);
    SpecSetExponent(0);
    q = &gLightSpecThreshold.x;
    q++;
    SpecSetThreshold(gLightSpecThreshold.x, *(q++), *q);
    light = (S218CE8Light *) (((u8 *) gFldPointLights) + 8);
    D_0023AF3C = 0.0f;
    {
        f32 g = light->unk28;
        gFldLightColorR = g;
        gFldLightColorG = g;
        gFldLightColorB = g;
    }
    gFldLightAmbientIntensity = 0.0f;
    gFldLightDiffuseIntensity = 0.0f;
    if (light->flags & 1) {
        gFldLightAmbientIntensity = (D_0023AF3C = light->unk3C);
        D_0023AF3C = light->unk3C;
    }
    light = (S218CE8Light *) (((u8 *) gFldPointLights) + 0x50);
    if (light->flags & 1) {
        gFldLightDiffuseIntensity = light->unk3C;
    }
    gModelPointLightsApplied = 0;
    FldPointLightBuildViewList();
    FldPointLightApplyGlobal();
}
