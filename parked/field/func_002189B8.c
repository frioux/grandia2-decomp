/* score 235 - near miss, registers or instruction order differ */
#include "common.h"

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
extern u8 *D_00236E44;
extern u8 *func_001FCDD8(void);
extern S2189B8Light *func_0021A488(s32);
extern void func_00218330(f32, f32, f32);
extern void func_00218380(f32, f32, f32);

void func_002189B8(void) {
    S2189B8Setting *setting;
    S2189B8Setting *base;
    S2189B8Light *light;
    s32 index;
    f32 pitch;
    f32 yaw;
    f32 x;
    f32 y;
    short new_var;
    f32 z;
    index = *D_00236E44;
    base = *((S2189B8Setting **) (func_001FCDD8() + 0x4C));
    if (base == 0) {
        return;
    }
    light = func_0021A488(0);
    setting = &base[index];
    light->enabled = setting->flags & 1;
    light->range = setting->range0;
    light->colour[0] = setting->colour0[0];
    light->colour[1] = setting->colour0[1];
    light->colour[2] = setting->colour0[2];
    pitch = setting->pitch;
    yaw = setting->yaw;
    light = func_0021A488(1);
    light->enabled = (((u16) setting->flags) >> 1) & 1;
    x = (*((f32 (**)(s32)) 0x100A44))((s32) ((yaw * 65536.0) / 360.0));
    x = x * (*((f32 (**)(s32)) 0x100598))((s32) ((pitch * 65536.0) / 360.0));
    z = (*((f32 (**)(s32)) 0x100598))((s32) ((yaw * 65536.0) / 360.0));
    z = z * (*((f32 (**)(s32)) 0x100598))((s32) ((pitch * 65536.0) / 360.0));
    y = (*((f32 (**)(s32)) 0x100A60))((s32) ((pitch * 65536.0) / 360.0));
    y = (-y) * (*((f32 (**)(f32)) 0x101994))((z * z) + (x * x));
    light->direction[0] = x;
    light->direction[2] = z;
    light->direction[1] = y;
    light->range = setting->range1;
    light->falloff = setting->falloff1;
    light->colour[0] = setting->colour1[0];
    light->colour[1] = setting->colour1[1];
    light->colour[2] = setting->colour1[2];
    light = func_0021A488(2);
    new_var = (unsigned long) setting->flags;
    light->enabled = (new_var >> 2) & 1;
    light->range = setting->colour2[0];
    light->colour[0] = setting->colour2[1];
    light->colour[1] = setting->colour2[2];
    light->colour[2] = setting->colour2[3];
    (*((void (**)(f32, f32, f32)) 0x103384))(setting->fog[0], setting->fog[1], setting->fog[2]);
    func_00218380(setting->fog[0], setting->fog[1], setting->fog[2]);
    (*((void (**)(s32)) 0x10335C))(0);
    (*((void (**)(f32, f32, f32)) 0x103388))(setting->ambient[0], setting->ambient[1], setting->ambient[2]);
    func_00218330(setting->ambient[0], setting->ambient[1], setting->ambient[2]);
}
