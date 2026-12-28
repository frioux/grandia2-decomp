#include "common.h"
#include "field_light.h"

extern s32 func_00208AE0(s32);
extern u32 gBattleParams;
extern s32 D_0023A238;

void FieldLightGetPosXYZMain(FieldLight *light, f32 *x, f32 *y, f32 *z) {
    *x = light->pos[0];
    *y = light->pos[1];
    *z = light->pos[2];
}

void FieldLightEnableMain(FieldLight *light) {
    light->flags |= 1;
}

void FieldLightDisableMain(FieldLight *light) {
    light->flags &= ~1;
}

void func_001FAD70(void) {
    D_0023A238 = 0;
    gBattleParams = func_00208AE0(0x228);
}
