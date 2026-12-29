#include "common.h"
#include "field_light.h"

void LightSetDirectionOccOp(FieldLight *light, f32 *v) {
    light->direction[0] = *v++;
    light->direction[1] = v[0];
    light->direction[2] = v[1];
}
