#include "common.h"
#include "field_light.h"

void LightGetIntensityState(FieldLight *light, f32 *x, f32 *y) {
    *x = light->unk3C[0];
    *y = light->unk3C[1];
}

void func_001FACC0(FieldLight *light, f32 x, f32 y) {
    light->unk34[0] = x;
    light->unk34[1] = y;
}

void LightSetRangeState(FieldLight *light, f32 x, f32 y) {
    light->unk1C[0] = x;
    light->unk1C[1] = y;
}

void LightSetPositionState(FieldLight *light, f32 *v) {
    light->pos[0] = *v++;
    light->pos[1] = v[0];
    light->pos[2] = v[1];
}
