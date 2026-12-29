#include "common.h"
#include "ninja.h"
#include "slots.h"

typedef struct {
    s16 id;
    u8 type;
    u8 enabled;
    u8 pad4[0x20];
    f32 unk24;
    u8 pad28[0x14];
    f32 range;
    u8 pad40[4];
    s32 unk44;
} FieldLight;

typedef struct {
    s32 count;
    s32 unk4;
    FieldLight lights[1];
} FieldLightSet;

extern FieldLightSet *gFldPointLights;
extern u8 *gFldLightViewList;
extern void *FieldStaticAlloc32(s32);
extern FieldLight *FldPointLightGet(s32);
extern void LightSetColorDraw(FieldLight *, f32, f32, f32);
extern void LightSetDirectionDraw(FieldLight *, NJS_VECTOR *);
extern void LightSetDirectionXYZDraw(FieldLight *, f32, f32, f32);
extern void LightSetAngleDraw(FieldLight *, f32, f32);
extern void LightSetRangeDraw(FieldLight *, f32, f32);
extern void LightSetPositionXYZDraw(FieldLight *, f32, f32, f32);

void FldPointLightInit(void) {
    NJS_VECTOR direction;
    f32 x;
    f32 y;
    f32 z;
    FieldLight *light;
    s32 i;

    gFldPointLights = FieldStaticAlloc32(0x1200);
    gFldLightViewList = FieldStaticAlloc32(0x784);
    gFldPointLights->count = 7;
    gFldPointLights->unk4 = 0x40;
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
    light->id = 2;
    light->type = 2;
    LightSetColorDraw(light, 1.0f, 1.0f, 1.0f);
    light->range = 0.7f;
    light->unk24 = 0.0f;
    LightSetPositionXYZDraw(light, 0.0f, 300.0f, 0.0f);
    LightSetRangeDraw(light, 400.0f, 1000.0f);
    LightSetAngleDraw(light, 10.0f, 30.0f);
    x = njSin(-0x6000);
    x *= njCos(0x2000);
    direction.x = x;
    z = njCos(-0x6000);
    z *= njCos(0x2000);
    direction.z = z;
    y = njTan(0x2000);
    direction.y = -y * sqrtf(direction.x * direction.x + direction.z * direction.z);
    LightSetDirectionDraw(light, &direction);
    light->unk44 = 0;
    LightSetRangeDraw(light, 400.0f, 5000.0f);
    LightSetAngleDraw(light, 10.0f, 30.0f);
    light = FldPointLightGet(2);
    light->id = 3;
    light->type = 1;
    light->enabled = 1;
    LightSetColorDraw(light, -0.1f, -0.1f, 0.1f);
    light->range = 1.0f;
    LightSetDirectionXYZDraw(light, 0.0f, -1.0f, 0.0f);
    LightSetPositionXYZDraw(light, 0.0f, 300.0f, 0.0f);
    LightSetRangeDraw(light, 400.0f, 5000.0f);
    LightSetAngleDraw(light, 10.0f, 30.0f);
    LightSetColorDraw(light, 1.0f, 1.0f, 1.0f);
    light->unk24 = 0.0f;
    gFldPointLights->count = 0x40;
    for (i = 3; i < gFldPointLights->count; i++) {
        light = FldPointLightGet(i);
        light->id = i + 1;
        light->enabled = 0;
        light->unk44 = 0;
        light->type = 3;
        LightSetDirectionXYZDraw(light, 0.0f, -1.0f, 0.0f);
        LightSetPositionXYZDraw(light, 0.0f, 300.0f, 0.0f);
        LightSetColorDraw(light, 1.0f, 1.0f, 1.0f);
        LightSetRangeDraw(light, 400.0f, 5000.0f);
        LightSetAngleDraw(light, 10.0f, 30.0f);
        light->range = 0.7f;
    }
    gFldPointLights->count = 7;
    gFldPointLights->lights[1].enabled = 1;
    ((void (*)(s32)) * (s32 *) njCnkSetEasyMultiLightSlot)(4);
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
