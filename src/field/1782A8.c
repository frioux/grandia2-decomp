#include "common.h"
#include "field_light.h"

void LightSetPosition(FieldLight *light, f32 *pos) {
    light->pos[0] = *pos++;
    light->pos[1] = *pos;
    light->pos[2] = pos[1];
}
