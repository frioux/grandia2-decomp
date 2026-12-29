/* score 580 - near miss, registers or instruction order differ */
#include "common.h"
#include "slots.h"

typedef struct  {
    s16 id;
    u8 type;
    u8 enabled;
    u8 pad4[0x20];
    f32 unk24;
    u8 pad28[0x14];
    f32 range;
    u8 pad40[4];
    s32 unk44;
} S218468Light;
extern s32 *gFldPointLights[];
extern volatile s32 gFldLightViewList;
extern s32 FieldStaticAlloc32(s32);
extern S218468Light *FldPointLightGet();
extern void LightSetColorDraw(S218468Light *, f32, f32, f32);
extern void LightSetDirectionDraw();
extern void LightSetDirectionXYZDraw(S218468Light *, f32, f32, f32);
extern void LightSetAngleDraw(S218468Light *, f32, f32);
extern void LightSetRangeDraw(S218468Light *, f32, f32);
extern void LightSetPositionXYZDraw(S218468Light *, f32, f32, f32);

void FldPointLightInit(void) {
    f32 direction[4];
    S218468Light *light;
    s32 i;
    f32 y;
    gFldPointLights[0] = (s32 *) FieldStaticAlloc32(0x1200);
    gFldLightViewList = FieldStaticAlloc32(0x784);
    gFldPointLights[0][0] = 7;
    gFldPointLights[0][1] = 0x40;
    light = FldPointLightGet(0);
    light->id = 1;
    light->type = 0;
    light->enabled = 1;
    light->unk44 = 0;
    LightSetColorDraw(light, 1.0f, 1.0f, 1.0f);
    light->range = 0.4f;
    LightSetDirectionXYZDraw(light, 0.0f, -1.0f, 0.0f);
    LightSetPositionXYZDraw(light, 0.0f, 300.0f, 0.0f);
    light->unk24 = 0.0f;
    LightSetColorDraw(light, 1.0f, 1.0f, 1.0f);
    LightSetRangeDraw(light, 400.0f, 1000.0f);
    LightSetAngleDraw(light, 10.0f, 30.0f);
    light = FldPointLightGet(1);
    light->unk44 = 0;
    light->enabled = 1;
    light->type = (light->id = 2);
    LightSetColorDraw(light, 1.0f, 1.0f, 1.0f);
    light->range = 0.7f;
    light->unk24 = 0.0f;
    LightSetPositionXYZDraw(light, 0.0f, 300.0f, 0.0f);
    LightSetRangeDraw(light, 400.0f, 1000.0f);
    LightSetAngleDraw(light, 10.0f, 30.0f);
    y = njSin(-0x6000);
    direction[0] = y * njCos(0x2000);
    y = njCos(-0x6000);
    direction[2] = y * njCos(0x2000);
    y = njTan(0x2000);
    direction[1] = (-y) * sqrtf((direction[0] * direction[0]) + (direction[2] * direction[2]));
    LightSetDirectionDraw(light);
    light->unk44 = 0;
    LightSetRangeDraw(light, 400.0f, 5000.0f);
    LightSetAngleDraw(light, 10.0f, 30.0f);
    light = FldPointLightGet(2);
    light->enabled = 1;
    light->type = 1;
    light->id = 3;
    LightSetColorDraw(light, -0.1f, -0.1f, 0.1f);
    light->range = 1.0f;
    LightSetDirectionXYZDraw(light, 0.0f, -1.0f, 0.0f);
    LightSetPositionXYZDraw(light, 0.0f, 300.0f, 0.0f);
    LightSetRangeDraw(light, 400.0f, 5000.0f);
    LightSetAngleDraw(light, 10.0f, 30.0f);
    LightSetColorDraw(light, 1.0f, 1.0f, 1.0f);
    light->unk24 = 0.0f;
    gFldPointLights[0][0] = 0x40;
    i = 3;
    do {
        light = FldPointLightGet(i, direction);
        i++;
        light->id = i;
        light->enabled = 0;
        light->unk44 = 0;
        light->type = 3;
        LightSetDirectionXYZDraw(light, 0.0f, -1.0f, 0.0f);
        LightSetPositionXYZDraw(light, 0.0f, 300.0f, 0.0f);
        do {
            LightSetColorDraw(light, 1.0f, 1.0f, 1.0f);
        }
        while (0);
        LightSetRangeDraw(light, 400.0f, 5000.0f);
        LightSetAngleDraw(light, 10.0f, 30.0f);
        light->range = 0.7f;
    }
    while (i < gFldPointLights[0][0]);
    ((u8 *) gFldPointLights[0])[0x53] = 1;
    gFldPointLights[0][0] = 7;
    do {
        (*((s32 (**)(s32)) njCnkSetEasyMultiLightSlot))(4);
    }
    while (0);
    njCnkSetSimpleMultiLight(4);
    func_0025DC70();
    njCnkSetGaMultiLightNum(4);
    njCnkSetGaMultiExtraColorSwitch(1);
    func_0025E0B8(0);
    SpecSetOffset(1.0f, 1.0f, 1.0f);
    SpecSetExponent(0);
    SpecSetThreshold(1.0f, 1.0f, 1.0f);
    LightSetCalcThreshold(100.0f);
}
