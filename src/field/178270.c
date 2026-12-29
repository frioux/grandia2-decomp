#include "common.h"
#include "field_light.h"

void LightGetIntensity(FieldLight *light, f32 *a, f32 *b) {
    *a = light->unk3C[0];
    *b = light->unk3C[1];
}

void LightSetSpotAngles(FieldLight *light, f32 a, f32 b) {
    light->unk34[0] = a;
    light->unk34[1] = b;
}

void LightSetRange(FieldLight *light, f32 a, f32 b) {
    light->unk1C[0] = a;
    light->unk1C[1] = b;
}
