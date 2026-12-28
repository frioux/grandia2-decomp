#include "common.h"
#include "field_light.h"

void LightGetPosition(FieldLight *light, f32 *out) {
    *out++ = light->pos[0];
    *out = light->pos[1];
    out[1] = light->pos[2];
}
