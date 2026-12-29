#include "common.h"
#include "slots.h"

typedef struct  {
    u8 pad0[3];
    u8 enabled;
    u8 pad4[0xC];
    f32 direction[3];
    u8 pad1C[0xC];
    f32 colour[3];
    u8 pad34[8];
    f32 range;
    f32 falloff;
} S2189B8Light;
typedef struct  {
    u8 pad0[2];
    u16 flags;
    f32 range0;
    f32 colour0[3];
    f32 pitch;
    f32 yaw;
    f32 range1;
    f32 falloff1;
    f32 colour1[3];
    f32 colour2[4];
    f32 ambient[3];
    f32 fog[3];
    u8 pad58[0x1C];
} S2189B8Setting;
extern u8 *gSaveTimeOfDayPtr;
extern u8 *FldCamConfigGet(void);
extern S2189B8Light *FldPointLightGet(s32);
extern void LightSetSpecThreshold(f32, f32, f32);
extern void LightSetSpecOffset(f32, f32, f32);

void FldPointLightApplyTime(void) {
    S2189B8Setting *setting;
    S2189B8Setting *base;
    S2189B8Light *light;
    s32 index;
    f32 pitch;
    f32 yaw;
    f32 x;
    f32 y;
    f32 z;
    short new_var; /* matching quirk */
    index = *gSaveTimeOfDayPtr;
    base = *((S2189B8Setting **) (FldCamConfigGet() + 0x4C));
    if (base == 0) {
        return;
    }
    light = FldPointLightGet(0);
    setting = &base[index];
    light->enabled = setting->flags & 1;
    light->range = setting->range0;
    light->colour[0] = setting->colour0[0];
    light->colour[1] = setting->colour0[1];
    light->colour[2] = setting->colour0[2];
    pitch = setting->pitch;
    yaw = setting->yaw;
    light = FldPointLightGet(1);
    {
        u64 bits = setting->flags;
        light->enabled = (bits & 2) >> 1;
    }
    x = njSin((s32) ((yaw * 65536.0) / 360.0));
    x = x * njCos((s32) ((pitch * 65536.0) / 360.0));
    z = njCos((s32) ((yaw * 65536.0) / 360.0));
    z = z * njCos((s32) ((pitch * 65536.0) / 360.0));
    y = -njTan((s32) ((pitch * 65536.0) / 360.0)) * sqrtf((x * x) + (z * z));
    light->direction[0] = x;
    light->direction[2] = z;
    light->direction[1] = y;
    light->range = setting->range1;
    light->falloff = setting->falloff1;
    light->colour[0] = setting->colour1[0];
    light->colour[1] = setting->colour1[1];
    light->colour[2] = setting->colour1[2];
    light = FldPointLightGet(2);
    new_var = (unsigned long) setting->flags;
    light->enabled = (new_var >> 2) & 1;
    light->range = setting->colour2[0];
    light->colour[0] = setting->colour2[1];
    light->colour[1] = setting->colour2[2];
    light->colour[2] = setting->colour2[3];
    SpecSetOffset(setting->fog[0], setting->fog[1], setting->fog[2]);
    LightSetSpecOffset(setting->fog[0], setting->fog[1], setting->fog[2]);
    SpecSetExponent(0);
    SpecSetThreshold(setting->ambient[0], setting->ambient[1], setting->ambient[2]);
    LightSetSpecThreshold(setting->ambient[0], setting->ambient[1], setting->ambient[2]);
}
