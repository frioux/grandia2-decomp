#include "common.h"
#include "field_light.h"

void LightGetDirectionXYZ(FieldLight *light, f32 *out) {
    *out = light->direction[0];
    *out = light->direction[1]; /* the same place three times, as on the disc */
    *out = light->direction[2];
}

void LightSetIntensity(FieldLight *light, f32 a, f32 b) {
    light->intensity[0] = a;
    light->intensity[1] = b;
}
