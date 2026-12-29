#include "common.h"
#include "field_light.h"

void LightSetDirectionXYZOccOp(FieldLight *light, f32 x, f32 y, f32 z) {
    light->direction[0] = x;
    light->direction[1] = y;
    light->direction[2] = z;
}
