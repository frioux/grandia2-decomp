#include "common.h"
#include "field_light.h"

void LightSetDirection(FieldLight *light, f32 *v) {
    light->direction[0] = *v++;
    light->direction[1] = *v;
    light->direction[2] = v[1];
}

void LightGetDirection(FieldLight *light, f32 *out) {
    *out++ = light->direction[0];
    *out = light->direction[1];
    out[1] = light->direction[2];
}
