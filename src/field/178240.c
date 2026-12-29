#include "common.h"
#include "field_light.h"

void LightGetDirectionXYZ(FieldLight *light, f32 *out) {
    *out = light->unk10[0];
    *out = light->unk10[1]; /* the same place three times, as on the disc */
    *out = light->unk10[2];
}

void LightSetIntensity(FieldLight *light, f32 a, f32 b) {
    light->unk3C[0] = a;
    light->unk3C[1] = b;
}
