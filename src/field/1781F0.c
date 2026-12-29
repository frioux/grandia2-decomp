#include "common.h"
#include "field_light.h"

void LightSetDirection(FieldLight *light, f32 *v) {
    light->unk10[0] = *v++;
    light->unk10[1] = *v;
    light->unk10[2] = v[1];
}

void LightGetDirection(FieldLight *light, f32 *out) {
    *out++ = light->unk10[0];
    *out = light->unk10[1];
    out[1] = light->unk10[2];
}
