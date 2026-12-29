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

extern FieldLightSet *D_0024945C;
extern u8 *D_00249458;
extern void *FieldStaticAlloc32(s32);
extern FieldLight *FldPointLightGet(s32);
extern void func_00217BA8(FieldLight *, f32, f32, f32);
extern void func_00217BC0(FieldLight *, NJS_VECTOR *);
extern void func_00217C00(FieldLight *, f32, f32, f32);
extern void func_00217C58(FieldLight *, f32, f32);
extern void func_00217C68(FieldLight *, f32, f32);
extern void func_00217CB8(FieldLight *, f32, f32, f32);

void func_00218468(void) {
    NJS_VECTOR direction;
    f32 x;
    f32 y;
    f32 z;
    FieldLight *light;
    s32 i;

    D_0024945C = FieldStaticAlloc32(0x1200);
    D_00249458 = FieldStaticAlloc32(0x784);
    D_0024945C->count = 7;
    D_0024945C->unk4 = 0x40;
    light = FldPointLightGet(0);
    light->id = 1;
    light->type = 0;
    light->enabled = 1;
    light->unk44 = 0;
    func_00217BA8(light, 1.0f, 1.0f, 1.0f);
    light->range = 0.4f;
    func_00217C00(light, 0.0f, -1.0f, 0.0f);
    func_00217CB8(light, 0.0f, 300.0f, 0.0f);
    light->unk24 = 0.0f;
    func_00217BA8(light, 1.0f, 1.0f, 1.0f);
    func_00217C68(light, 400.0f, 1000.0f);
    func_00217C58(light, 10.0f, 30.0f);
    light = FldPointLightGet(1);
    light->unk44 = 0;
    light->enabled = 1;
    light->id = 2;
    light->type = 2;
    func_00217BA8(light, 1.0f, 1.0f, 1.0f);
    light->range = 0.7f;
    light->unk24 = 0.0f;
    func_00217CB8(light, 0.0f, 300.0f, 0.0f);
    func_00217C68(light, 400.0f, 1000.0f);
    func_00217C58(light, 10.0f, 30.0f);
    x = njSin(-0x6000);
    x *= njCos(0x2000);
    direction.x = x;
    z = njCos(-0x6000);
    z *= njCos(0x2000);
    direction.z = z;
    y = njTan(0x2000);
    direction.y = -y * sqrtf(direction.x * direction.x + direction.z * direction.z);
    func_00217BC0(light, &direction);
    light->unk44 = 0;
    func_00217C68(light, 400.0f, 5000.0f);
    func_00217C58(light, 10.0f, 30.0f);
    light = FldPointLightGet(2);
    light->id = 3;
    light->type = 1;
    light->enabled = 1;
    func_00217BA8(light, -0.1f, -0.1f, 0.1f);
    light->range = 1.0f;
    func_00217C00(light, 0.0f, -1.0f, 0.0f);
    func_00217CB8(light, 0.0f, 300.0f, 0.0f);
    func_00217C68(light, 400.0f, 5000.0f);
    func_00217C58(light, 10.0f, 30.0f);
    func_00217BA8(light, 1.0f, 1.0f, 1.0f);
    light->unk24 = 0.0f;
    D_0024945C->count = 0x40;
    for (i = 3; i < D_0024945C->count; i++) {
        light = FldPointLightGet(i);
        light->id = i + 1;
        light->enabled = 0;
        light->unk44 = 0;
        light->type = 3;
        func_00217C00(light, 0.0f, -1.0f, 0.0f);
        func_00217CB8(light, 0.0f, 300.0f, 0.0f);
        func_00217BA8(light, 1.0f, 1.0f, 1.0f);
        func_00217C68(light, 400.0f, 5000.0f);
        func_00217C58(light, 10.0f, 30.0f);
        light->range = 0.7f;
    }
    D_0024945C->count = 7;
    D_0024945C->lights[1].enabled = 1;
    ((void (*)(s32)) * (s32 *) njCnkSetEasyMultiLightSlot)(4);
    njCnkSetSimpleMultiLight(4);
    func_0025DC70();
    njCnkSetGaMultiLightNum(4);
    njCnkSetGaMultiExtraColorSwitch(1);
    func_0025E0B8(0);
    func_0025E018(1.0f, 1.0f, 1.0f);
    func_0025DD60(0);
    func_0025E030(1.0f, 1.0f, 1.0f);
    func_0025DD80(100.0f);
}
