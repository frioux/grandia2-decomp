#include "common.h"
#include "field_light.h"

void LightSetColor(FieldLight *light, f32 r, f32 g, f32 b) {
    light->color[0] = r;
    light->color[1] = g;
    light->color[2] = b;
}
