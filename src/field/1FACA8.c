#include "common.h"
#include "field_light.h"

void LightGetIntensityState(FieldLight *light, f32 *x, f32 *y) {
    *x = light->intensity[0];
    *y = light->intensity[1];
}

void LightSetSpotAnglesState(FieldLight *light, f32 x, f32 y) {
    light->spotAngle[0] = x;
    light->spotAngle[1] = y;
}

void LightSetRangeState(FieldLight *light, f32 x, f32 y) {
    light->range[0] = x;
    light->range[1] = y;
}

void LightSetPositionState(FieldLight *light, f32 *v) {
    light->pos[0] = *v++;
    light->pos[1] = v[0];
    light->pos[2] = v[1];
}
