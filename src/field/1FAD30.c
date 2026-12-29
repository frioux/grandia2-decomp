#include "common.h"
#include "field_light.h"

extern s32 FieldStaticAlloc32(s32);
extern u32 gBattleParams;
extern s32 gBattleDataBuffer;

void LightGetPositionXYZState(FieldLight *light, f32 *x, f32 *y, f32 *z) {
    *x = light->pos[0];
    *y = light->pos[1];
    *z = light->pos[2];
}

void LightOnState(FieldLight *light) {
    light->flags |= 1;
}

void LightOffState(FieldLight *light) {
    light->flags &= ~1;
}

s32 FieldBattleParamsAlloc(void) {
    gBattleDataBuffer = 0;
    return gBattleParams = FieldStaticAlloc32(0x228);
}
