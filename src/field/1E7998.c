#include "common.h"
#include "field_light.h"

void LightGetIntensityOccOp(FieldLight *light, f32 *x, f32 *y) {
    *x = light->intensity[0];
    *y = light->intensity[1];
}

void LightSetSpotAnglesOccOp(FieldLight *light, f32 x, f32 y) {
    light->spotAngle[0] = x;
    light->spotAngle[1] = y;
}

void LightSetRangeOccOp(FieldLight *light, f32 x, f32 y) {
    light->range[0] = x;
    light->range[1] = y;
}
