#include "common.h"
#include "field_light.h"

/* Writes all three to the same place. */
void LightGetDirectionXYZOccOp(FieldLight *light, f32 *out) {
    *out = light->direction[0];
    *out = light->direction[1];
    *out = light->direction[2];
}

void LightSetIntensityOccOp(FieldLight *light, f32 x, f32 y) {
    light->intensity[0] = x;
    light->intensity[1] = y;
}
