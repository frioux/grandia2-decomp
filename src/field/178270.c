#include "common.h"
#include "field_light.h"

void LightGetIntensity(FieldLight *light, f32 *a, f32 *b) {
    *a = light->intensity[0];
    *b = light->intensity[1];
}

void LightSetSpotAngles(FieldLight *light, f32 a, f32 b) {
    light->spotAngle[0] = a;
    light->spotAngle[1] = b;
}

void LightSetRange(FieldLight *light, f32 a, f32 b) {
    light->range[0] = a;
    light->range[1] = b;
}
