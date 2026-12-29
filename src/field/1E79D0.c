#include "common.h"
#include "field_light.h"

void LightSetPositionOccOp(FieldLight *light, f32 *v) {
    light->pos[0] = *v++;
    light->pos[1] = v[0];
    light->pos[2] = v[1];
}
